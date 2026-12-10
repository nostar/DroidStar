/* SPDX-License-Identifier: GPL-3.0-or-later */

#include <string.h>
#include "enc_frame_quantize.h"
#include "enc_voice_frame_quantize.h"
#include "enc_vuv_pitch_final.h"
#include "enc_spec_amps_stage.h"
#include "enc_dtx_state_reset.h"
#include "enc_dtx_level_change.h"
#include "enc_tone_pick_detected.h"
#include "enc_tone_frame.h"
#include "util_tone_id_class.h"
#include "util_param_fields_xfer.h"
#include "clean.h"
#include "quant_pitch_encode.h"
#include "quant_params_init.h"
#include "spec_pred_resample.h"
#include "tab_tone_f0.h"

#define EFQ_PITCH_SHIFT 7

struct efq_work {
    uint16_t st[ENC_ST_WORDS];
    uint8_t sv[ENC_ST_WORDS], sd[ENC_ST_WORDS];
    int miss;
};

struct efq_ctx {
    struct efq_work W;
    struct efq_io *IO;
    struct evfq_io E;
};

static int want_st(struct efq_ctx *c, int off, int n)
{
    int i, ok = 1;
    for (i = 0; i < n; i++)
        if (!c->W.sv[off + i]) { c->IO->st_need[off + i] = 1; ok = 0; }
    if (!ok) c->W.miss = 1;
    return ok;
}

static void def_st(struct efq_ctx *c, int off, int n)
{
    int i;
    for (i = 0; i < n; i++) c->W.sv[off + i] = c->W.sd[off + i] = 1;
}

static void set_dbl(uint16_t *w, uint32_t v)
{
    w[0] = (uint16_t)(v >> 16);
    w[1] = (uint16_t)v;
}

static void build_table(struct efq_ctx *c, uint16_t pt[EPT_WORDS], uint8_t pv[EPT_WORDS], uint16_t cmode)
{
    memset(pt, 0, EPT_WORDS * sizeof pt[0]);
    set_dbl(pt + EVP_B_PTR, EPT_TO_B);
    set_dbl(pt + EVP_A_PTR, EPT_TO_A);
    set_dbl(pt + EVP_VAL_PTR, EPT_TO_VAL);
    set_dbl(pt + EVP_SCORE_PTR, EPT_TO_SCORE);
    pt[EVP_PREV] = c->W.st[EFQ_ST_PREV];
    set_dbl(pt + EPT_SPEC, EPT_TO_SPEC);
    set_dbl(pt + EPT_EXP, EPT_TO_EXP);
    set_dbl(pt + EFQ_PT_BLK37C, ENC_ST_BLK_37C);
    set_dbl(pt + EVP_X_PTR, EPT_TO_X);
    pt[EVP_MASK] = c->W.st[EFQ_ST_MASK];
    pt[EPT_NS_ON] = (uint16_t)((cmode & EFQ_CMODE_NS) != 0);
    set_dbl(pt + EPT_NS_LEVEL, EPT_TO_NS_LEVEL);
    set_dbl(pt + EPT_NS_STATE, EPT_TO_NS_STATE);
    set_dbl(pt + EPT_NS_FN, ESAS_NS_FN);
    pt[EPT_OFFSET] = (uint16_t)EFQ_LOG_OFFSET;
    pt[EVP_LEVEL_HI] = c->W.st[EFQ_ST_LVL_HI];
    pt[EVP_LEVEL_LO] = c->W.st[EFQ_ST_LVL_LO];
    memset(pv, 1, EPT_WORDS);
    pv[EVP_PREV + 1] = 0;
}

static int voice(struct efq_ctx *c, int16_t type, uint16_t cmode, const int16_t *level, uint16_t *bits)
{
    int i, rc;
    memcpy(c->E.st, c->W.st, sizeof c->E.st);
    memcpy(c->E.st_valid, c->W.sv, sizeof c->E.st_valid);
    memcpy(c->E.p0, c->IO->p0, sizeof c->E.p0);
    memcpy(c->E.p0_valid, c->IO->p0_valid, sizeof c->E.p0_valid);
    memcpy(c->E.p1, c->IO->p1, sizeof c->E.p1);
    memcpy(c->E.p1_valid, c->IO->p1_valid, sizeof c->E.p1_valid);
    build_table(c, c->E.pt, c->E.pt_valid, cmode);
    for (i = 0; i < EVFQ_SIL_WORDS; i++) {
        c->E.sil[i] = level ? (uint16_t)level[i] : 0;
        c->E.sil_valid[i] = level != 0;
    }
    c->E.st_addr = 0;
    rc = enc_voice_frame_quantize(&c->E, type);
    if (rc == EVFQ_BAD) return EFQ_BAD;
    if (rc == EVFQ_NEED) {
        for (i = 0; i < EPT_WORDS; i++)
            if (c->E.pt_need[i]) return EFQ_BAD;
        for (i = 0; i < EVFQ_SIL_WORDS; i++)
            if (c->E.sil_need[i]) return EFQ_BAD;
        for (i = 0; i < ENC_ST_WORDS; i++)
            if (c->E.st_need[i]) { c->IO->st_need[i] = 1; c->W.miss = 1; }
        for (i = 0; i < DP_WORDS; i++) {
            if (c->E.p0_need[i]) { c->IO->p0_need[i] = 1; c->W.miss = 1; }
            if (c->E.p1_need[i]) { c->IO->p1_need[i] = 1; c->W.miss = 1; }
        }
        return c->W.miss ? EFQ_NEED : EFQ_BAD;
    }
    for (i = 0; i < ENC_ST_WORDS; i++)
        if (c->E.st_def[i]) { c->W.st[i] = c->E.st[i]; c->W.sv[i] = c->W.sd[i] = 1; }
    memcpy(bits, c->E.bits, EFQ_FRAME_BITS * sizeof bits[0]);
    return EFQ_OK;
}

static int tone_q_written(int k)
{
    return k == QP_W2 || k == QP_W9 || k == QP_MODE || k == QP_VUV || k == QP_VUV + 1 || k == QP_W43
           || k == QP_L || k == QP_F0 || (k >= QP_AMP && k < QP_AMP + QP_NAMP) || k == QP_REPEAT;
}

static int tone(struct efq_ctx *c, int16_t id, int16_t amp, uint16_t *bits)
{
    uint16_t p[DP_WORDS], q[QP_WORDS];
    uint16_t hdr[2] = { 0, 0 };
    int cls = util_tone_id_class(id), i, qb = ENC_ST_QP;
    if (cls > 3) return EFQ_BAD;
    memset(p, 0, sizeof p);
    memset(q, 0, sizeof q);
    if (cls == 3) {

        uint8_t need[QP_NAMP] = { 0 };
        int16_t f0 = tab_tone_f0[id - 128], l = 0, x = 0, lp;
        (void)quant_pitch_encode(1, EFQ_PITCH_SHIFT, QPE_L_GAIN_DSTAR, &f0, &l, &x);
        if (l < 9 || l > DP_NAMP) return EFQ_BAD;
        if (!c->IO->p0_valid[DP_W7]) { c->IO->p0_need[DP_W7] = 1; c->W.miss = 1; }
        if (!want_st(c, qb + QP_L, 1)) return EFQ_NEED;
        lp = (int16_t)c->W.st[qb + QP_L];
        if (lp < 0 || lp > QP_NAMP) return EFQ_BAD;
        {
            int32_t step = spec_pred_resample_step(l, lp);
            for (i = 0; i < l; i++) {
                int k = spec_pred_resample_index(step, i);
                if (k == 0) need[0] = 1;
                else need[k - 1] = need[k] = 1;
            }
        }
        for (i = 0; i < QP_NAMP; i++)
            if (need[i]) want_st(c, qb + QP_AMP + i, 1);
        if (c->W.miss) return EFQ_NEED;
        p[DP_W7] = c->IO->p0[DP_W7];
        q[QP_L] = c->W.st[qb + QP_L];
        for (i = 0; i < QP_NAMP; i++)
            if (need[i]) q[QP_AMP + i] = c->W.st[qb + QP_AMP + i];
    }
    if (enc_tone_frame(id, amp, p, q, hdr, bits) < 0) return EFQ_BAD;
    if (cls == 3)
        for (i = 0; i < QP_WORDS; i++)
            if (tone_q_written(i)) { c->W.st[qb + i] = q[i]; def_st(c, qb + i, 1); }
    return EFQ_OK;
}

static int run(struct efq_ctx *c, uint16_t cmode, uint16_t *bits, uint16_t *flags)
{
    int16_t reset, id = 0, amp = 0, found;
    int32_t sum = 0;
    int i, rc, vad = ENC_ST_VAD, tr = ENC_ST_TONE;

    want_st(c, EFQ_ST_PREV, 1);
    want_st(c, EFQ_ST_MASK, 1);
    want_st(c, EFQ_ST_LVL_HI, 1);
    want_st(c, EFQ_ST_LVL_LO, 1);
    want_st(c, vad + DTX_FLAGS, 1);
    if (c->W.miss) return EFQ_NEED;
    reset = enc_dtx_state_reset(c->W.st[vad + DTX_FLAGS], &sum);
    if (reset) {
        set_dbl(c->W.st + vad + DTX_LEVEL_SUM, (uint32_t)sum);
        def_st(c, vad + DTX_LEVEL_SUM, 2);
    }
    if (cmode & EFQ_CMODE_TONE_SEND) {
        if (!want_st(c, tr + 1, 2)) return EFQ_NEED;
        id = (int16_t)c->W.st[tr + 2];
        amp = (int16_t)c->W.st[tr + 1];
        found = 1;
    } else {
        int16_t rec[TONE_REC_WORDS] = { 0 };
        int j, slot = -1;
        for (j = 0; j < TONE_REC_SLOTS && slot < 0; j++) {
            if (!want_st(c, tr + TONE_REC_ID + j, 1)) return EFQ_NEED;
            rec[TONE_REC_ID + j] = (int16_t)c->W.st[tr + TONE_REC_ID + j];
            if (rec[TONE_REC_ID + j] != TONE_NONE) slot = j;
        }
        if (slot >= 0) {
            if (!want_st(c, tr + TONE_REC_LEVEL + 2 * slot, 2)) return EFQ_NEED;
            rec[TONE_REC_LEVEL + 2 * slot] = (int16_t)c->W.st[tr + TONE_REC_LEVEL + 2 * slot];
            rec[TONE_REC_LEVEL + 2 * slot + 1] = (int16_t)c->W.st[tr + TONE_REC_LEVEL + 2 * slot + 1];
        }
        found = enc_tone_pick_detected(rec, &id, &amp);
    }
    if (found) {
        rc = tone(c, id, amp, bits);
        *flags = (uint16_t)((uint16_t)reset | EFQ_FLAG_TONE);
    } else if (reset || !(cmode & EFQ_CMODE_DTX)) {
        rc = voice(c, QPE_FRAME_VOICE, cmode, 0, bits);
        *flags = (uint16_t)((uint16_t)reset | EFQ_FLAG_VOICE);
    } else {
        int16_t level[DTX_BANDS], bm[DTX_BANDS], be[DTX_BANDS], r;
        want_st(c, vad + DTX_REC_BAND_M, 2 * DTX_BANDS);
        want_st(c, vad + DTX_REC_LEVEL_SUM, 2);
        if (c->W.miss) return EFQ_NEED;
        for (i = 0; i < DTX_BANDS; i++) {
            bm[i] = (int16_t)c->W.st[vad + DTX_REC_BAND_M + i];
            be[i] = (int16_t)c->W.st[vad + DTX_REC_BAND_E + i];
        }
        sum = (int32_t)(((uint32_t)c->W.st[vad + DTX_REC_LEVEL_SUM] << 16) | c->W.st[vad + DTX_REC_LEVEL_SUM + 1]);
        r = enc_dtx_level_change(level, &sum, bm, be);
        if (r) {
            set_dbl(c->W.st + vad + DTX_REC_LEVEL_SUM, (uint32_t)sum);
            def_st(c, vad + DTX_REC_LEVEL_SUM, 2);
        }
        rc = voice(c, QPE_FRAME_SILENCE, cmode, level, bits);
        *flags = (uint16_t)r;
    }
    return rc;
}

int enc_frame_quantize(struct efq_io *io, uint16_t cmode)
{
    struct efq_ctx ctx, *c = &ctx;
    uint16_t bits[EFQ_FRAME_BITS] = { 0 }, buf[PFX_WORDS] = { 0 };
    uint16_t flags = 0;
    int rc;
    memset(c, 0, sizeof *c);
    c->IO = io;
    memcpy(c->W.st, io->st, sizeof c->W.st);
    memcpy(c->W.sv, io->st_valid, sizeof c->W.sv);
    memset(c->W.sd, 0, sizeof c->W.sd);
    memset(io->st_need, 0, sizeof io->st_need);
    memset(io->p0_need, 0, sizeof io->p0_need);
    memset(io->p1_need, 0, sizeof io->p1_need);
    c->W.miss = 0;
    rc = run(c, cmode, bits, &flags);
    if (rc != EFQ_OK) return rc;
    util_param_fields_xfer(buf, bits, 1);
    util_copy16(io->bits, buf, PFX_WORDS);
    util_copy16(io->bits + PFX_WORDS, io->tail, EFQ_TAIL_WORDS);
    memcpy(io->st, c->W.st, sizeof c->W.st);
    memcpy(io->st_def, c->W.sd, sizeof c->W.sd);
    io->flags = flags;
    return EFQ_OK;
}
