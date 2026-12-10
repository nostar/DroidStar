/* SPDX-License-Identifier: GPL-3.0-or-later */

#include <string.h>
#include "dec_frame_params.h"
#include "bits_read_field.h"
#include "dec_pitch_frame_type.h"
#include "quant_vuv_index_to_mask.h"
#include "pitch_log_avg_to_f0_l.h"
#include "dec_pairmask_select.h"
#include "dec_tone_frame_unpack.h"
#include "dec_gain_decode.h"
#include "spec_decode_log_amps.h"
#include "dec_spec_avg_resampled.h"
#include "dec_params_copy_core.h"
#include "dec_params_commit.h"
#include "spec_pred_resample.h"
#include "tab_vuv_sizes.h"
#include "tab_vq_bits.h"

enum {
    DFP_B0_BITS = 7,
    DFP_B1_BITS = 4,
    DFP_PITCH_SCALE = 7,
    DFP_L_GAIN = 30324,
    DFP_VUV_MODE = 4,
    DFP_VUV_SIZE_MODE = 7,
    DFP_W1_DECODED = 255,
    DFP_CNT_MAX = 5,
    DFP_B0_LOW = 64,
    DFP_B0_HIGH = 124,
    DFP_W7_STEP = 20480,
    DFP_TONE_NONE = 1
};

static const int16_t b0_special = 34;
#define DFP_VUV_N (tab_vuv_sizes[1])
#define DFP_EVEN_MASK 0x55555555u

struct ws {
    uint16_t P[DP_WORDS], D[DP_WORDS], Q[QP_WORDS];
    struct dfp_masks *m;
    const uint16_t *bits, *cur;
    int16_t t1, type, x;
};

static int need_q(struct ws *w, int i, int k)
{
    int ok = 1;
    for (; k > 0; k--, i++)
        if (!w->m->qvalid[i] && !w->m->qdef[i]) { w->m->qneed[i] = 1; ok = 0; }
    return ok;
}

static int need_p(struct ws *w, int i, int k)
{
    int ok = 1;
    for (; k > 0; k--, i++)
        if (!w->m->pvalid[i] && !w->m->pdef[i]) { w->m->pneed[i] = 1; ok = 0; }
    return ok;
}

static int need_bits(struct ws *w, int k)
{
    int end = (int)(w->cur - w->bits) + k;
    if (end <= w->m->nbits) return 1;
    w->m->nbits_need = end;
    return 0;
}

static void need_resampled(struct ws *w, int l, int lp, int *ok)
{
    int32_t step = spec_pred_resample_step(l, lp);
    int i;
    for (i = 0; i < l; i++) {
        int k = spec_pred_resample_index(step, i);
        if (k > 0 && !need_q(w, QP_AMP + k - 1, 1)) *ok = 0;
        if (!need_q(w, QP_AMP + k, 1)) *ok = 0;
    }
}

static void def(uint8_t *mask, int i, int k) { memset(&mask[i], 1, (size_t)k); }

static void set_p(struct ws *w, int i, uint16_t v) { w->P[i] = v; w->m->pdef[i] = 1; }
static void set_d(struct ws *w, int i, uint16_t v) { w->D[i] = v; w->m->ddef[i] = 1; }
static void set_q(struct ws *w, int i, uint16_t v) { w->Q[i] = v; w->m->qdef[i] = 1; }

static uint32_t get32(const uint16_t *r, int i) { return (uint32_t)r[i] << 16 | r[i + 1]; }
static void set32(uint16_t *r, uint8_t *mask, int i, uint32_t v)
{
    r[i] = (uint16_t)(v >> 16);
    r[i + 1] = (uint16_t)v;
    def(mask, i, 2);
}

static int stage_header(struct ws *w, int16_t *b0, int16_t *b1)
{
    int16_t type, f0, l;
    if (!need_bits(w, DFP_B0_BITS + DFP_B1_BITS)) return DFP_NEED;
    *b0 = (int16_t)bits_read_field(&w->cur, DFP_B0_BITS);
    *b1 = (int16_t)bits_read_field(&w->cur, DFP_B1_BITS);
    w->x = dec_pitch_frame_type(*b0, DFP_PITCH_SCALE, DFP_L_GAIN, &type, &f0, &l);
    set_p(w, DP_MODE, (uint16_t)type);
    set_p(w, DP_F0, (uint16_t)f0);
    set_p(w, DP_L, (uint16_t)l);
    w->type = type;
    return DFP_OK;
}

static int stage_vuv(struct ws *w, int16_t b0, int16_t b1)
{
    int16_t idx, n = DFP_VUV_N;
    uint32_t mask, pat;
    if (b1 != 0) {
        idx = (int16_t)(uint16_t)((uint16_t)b1 + (uint16_t)n);
    } else {
        int16_t cnt;
        if (!need_q(w, QP_W44, 1)) return DFP_NEED;
        cnt = (int16_t)w->Q[QP_W44];
        if (b0 < DFP_B0_LOW && b0 == b0_special) {
            if (cnt > -DFP_CNT_MAX) set_q(w, QP_W44, (uint16_t)--cnt);
        } else if ((b0 < DFP_B0_LOW || (b0 > n + DFP_B0_LOW && b0 < DFP_B0_HIGH)) && cnt < DFP_CNT_MAX) {
            set_q(w, QP_W44, (uint16_t)++cnt);
        }
        if (cnt > 0 || b0 == b0_special) idx = n;
        else idx = (b0 & 63) <= n ? (int16_t)(b0 & 63) : n;
    }
    if (!need_q(w, QP_VUV, 2)) return DFP_NEED;
    if (quant_vuv_index_to_mask(&mask, &pat, w->type, DFP_VUV_MODE, DFP_VUV_SIZE_MODE, idx, get32(w->Q, QP_VUV)))
        return DFP_BAD;
    set32(w->D, w->m->ddef, DP_VUV, mask);
    set32(w->P, w->m->pdef, DP_VUV, pat);
    return DFP_OK;
}

static int stage_link(struct ws *w)
{
    int16_t f0, l;
    if ((w->type == PFT_VOICE && !need_q(w, QP_W2, 1)) || !need_q(w, QP_W43, 1)) return DFP_NEED;
    set_p(w, DP_W1, DFP_W1_DECODED);
    set_d(w, DP_MODE, (uint16_t)w->type);
    set_d(w, DP_W1, DFP_W1_DECODED);
    if (w->type == PFT_SILENCE) {
        set_d(w, DP_F0, w->P[DP_F0]);
        set_d(w, DP_L, w->P[DP_L]);
    } else {
        pitch_log_avg_to_f0_l((int32_t)get32(w->P, DP_VUV), (int32_t)get32(w->Q, QP_VUV), w->x,
                              (int16_t)w->Q[QP_W2], DFP_L_GAIN, &f0, &l);
        set_d(w, DP_F0, (uint16_t)f0);
        set_d(w, DP_L, (uint16_t)l);
    }
    set_d(w, DP_W7, dec_pairmask_select((int32_t)get32(w->D, DP_VUV), (int32_t)get32(w->Q, QP_VUV),
                                                (int16_t)w->Q[QP_W43], w->t1));
    set_p(w, DP_W7, dec_pairmask_select((int32_t)get32(w->P, DP_VUV), (int32_t)get32(w->D, DP_VUV),
                                                (int16_t)w->D[DP_W7], w->t1));
    return DFP_OK;
}

static int stage_tone(struct ws *w, int16_t *ret)
{
    int16_t prev;
    if (!need_p(w, DP_W1, 1) || !need_p(w, DP_W7, 1) || !need_q(w, DTF_PREV_L, 1) || !need_bits(w, DTF_BITS))
        return DFP_NEED;
    prev = (int16_t)w->Q[DTF_PREV_L];
    *ret = dec_tone_frame_unpack(w->P, w->D, &prev, &w->cur);
    set_q(w, DTF_PREV_L, (uint16_t)prev);
    def(w->m->pdef, DP_MODE, DP_W3);
    def(w->m->pdef, DP_VUV, DP_W7 - DP_VUV);
    def(w->m->pdef, DP_AMP, DP_NAMP);
    def(w->m->ddef, DP_MODE, DP_W3);
    def(w->m->ddef, DP_VUV, DP_PTR - DP_VUV);
    return DFP_OK;
}

static int stage_amps(struct ws *w)
{
    int16_t gain, l = (int16_t)w->P[DP_L], lp;
    int nb = tab_vq_bits[0], i, ok = 1;
    if (!need_bits(w, nb)) return DFP_NEED;
    for (i = 0; i < nb && i < 5; i++)
        if (w->cur[i] > 1u) return DFP_BAD;
    gain = dec_gain_decode(nb, l, &w->cur);
    set_q(w, QP_W9, (uint16_t)gain);
    if (!need_q(w, QP_L, 1)) return DFP_NEED;
    lp = (int16_t)w->Q[QP_L];
    if (l < 9 || l > DP_NAMP || lp < 0 || lp > QP_NAMP) return DFP_BAD;
    need_resampled(w, l, lp, &ok);
    if (!ok || !need_bits(w, SPEC_DEC_PRBA_BITS)) return DFP_NEED;
    for (i = 0; i < SPEC_DEC_PRBA_BITS; i++)
        if (w->cur[i] > 1u) return DFP_BAD;
    spec_decode_log_amps((int16_t *)w->P, gain, w->Q, &w->cur);
    def(w->m->pdef, DP_AMP, DP_NAMP);
    return DFP_OK;
}

static void copy_core(struct ws *w)
{
    dec_params_copy_core(w->D, w->P);
    def(w->m->ddef, DP_MODE, DP_W3);
    def(w->m->ddef, DP_VUV, DP_PTR - DP_VUV);
}

static int stage_output(struct ws *w)
{
    int16_t qmode;
    int i;
    if (!need_q(w, QP_MODE, 1)) return DFP_NEED;
    qmode = (int16_t)w->Q[QP_MODE];
    if (qmode == 2) {
        uint16_t vh = w->D[DP_VUV], vl = w->D[DP_VUV + 1], w7 = w->D[DP_W7];
        copy_core(w);
        w->D[DP_W7] = w7;
        w->D[DP_VUV] = vh;
        w->D[DP_VUV + 1] = vl;
        if (w->type != PFT_SILENCE)
            for (i = 0; i < DP_NAMP; i++) w->D[DP_AMP + i] = (uint16_t)((int16_t)w->D[DP_AMP + i] >> 1);
    } else if (w->type != PFT_SILENCE) {
        int16_t y[SPEC_PRED_NPREV];
        int l = (int16_t)w->D[DP_L], la, lb = (int16_t)w->P[DP_L], ok = 1;
        if (!need_q(w, QP_L, 1)) return DFP_NEED;
        la = (int16_t)w->Q[QP_L];
        if ((l > 0 && l < 9) || l > SPEC_PRED_NPREV || la < 0 || la > SPEC_PRED_NPREV
            || lb < 0 || lb > SPEC_PRED_NPREV)
            return DFP_BAD;
        if (l > 0) {
            need_resampled(w, l, la, &ok);
            if (!ok) return DFP_NEED;
            dec_spec_avg_resampled(y, (const int16_t *)&w->Q[QP_AMP], la, (const int16_t *)&w->P[DP_AMP], lb, l);
            for (i = 0; i < l; i++) set_d(w, DP_AMP + i, (uint16_t)y[i]);
        }
    } else {
        if (!need_q(w, QP_REPEAT, 1)) return DFP_NEED;
        if ((int16_t)w->Q[QP_REPEAT] < 2 && qmode != 3) {
            if (!need_q(w, QP_L, 1) || !need_q(w, QP_VUV, 2) || !need_q(w, QP_F0, 1) || !need_q(w, QP_W43, 1)
                || !need_q(w, QP_AMP, QP_NAMP))
                return DFP_NEED;
            set_d(w, DP_MODE, (uint16_t)qmode);
            set_d(w, DP_L, w->Q[QP_L]);
            set32(w->D, w->m->ddef, DP_VUV, get32(w->Q, QP_VUV));
            set_d(w, DP_F0, w->Q[QP_F0]);
            set_d(w, DP_W7, w->Q[QP_W43]);
            for (i = 0; i < DP_NAMP; i++) set_d(w, DP_AMP + i, w->Q[QP_AMP + i]);
        } else {
            copy_core(w);
        }
        if ((int16_t)w->D[DP_W7] > 0) {
            set_d(w, DP_W7, (uint16_t)((int16_t)w->D[DP_W7] - DFP_W7_STEP));
        } else {
            set_d(w, DP_W7, 0);
            set32(w->D, w->m->ddef, DP_VUV, get32(w->D, DP_VUV) & DFP_EVEN_MASK);
        }
    }
    return DFP_OK;
}

static int stage_commit(struct ws *w)
{
    if ((int16_t)w->P[DP_L] < 0) return DFP_BAD;
    dec_params_commit(w->Q, w->P, 1);
    def(w->m->qdef, QP_MODE, 2);
    def(w->m->qdef, QP_VUV, QP_W9 - QP_VUV);
    def(w->m->qdef, QP_AMP, QP_NAMP);
    def(w->m->qdef, QP_W43, 1);
    def(w->m->qdef, QP_REPEAT, 1);
    set_q(w, QP_W2, (uint16_t)w->x);
    return DFP_OK;
}

static int run(struct ws *w, int16_t *ret)
{
    int16_t b0, b1;
    int rc;
    if ((rc = stage_header(w, &b0, &b1)) != DFP_OK) return rc;
    if ((rc = stage_vuv(w, b0, b1)) != DFP_OK) return rc;
    if (w->type == PFT_VOICE || w->type == PFT_SILENCE) {
        if ((rc = stage_link(w)) != DFP_OK) return rc;
        if ((rc = stage_amps(w)) != DFP_OK) return rc;
        if ((rc = stage_output(w)) != DFP_OK) return rc;
        if ((rc = stage_commit(w)) != DFP_OK) return rc;
        *ret = 0;
        return DFP_OK;
    }
    if (w->type == PFT_TONE) return stage_tone(w, ret);
    *ret = DFP_TONE_NONE;
    return DFP_OK;
}

int dec_frame_params(uint16_t p[DP_WORDS], uint16_t d[DP_WORDS], uint16_t q[QP_WORDS],
                     const uint16_t *bits, int16_t t1, int16_t *ret, struct dfp_masks *m)
{
    struct ws w;
    int16_t r = 0;
    int rc;
    memcpy(w.P, p, sizeof w.P);
    memcpy(w.D, d, sizeof w.D);
    memcpy(w.Q, q, sizeof w.Q);
    memset(m->pneed, 0, sizeof m->pneed);
    memset(m->qneed, 0, sizeof m->qneed);
    memset(m->pdef, 0, sizeof m->pdef);
    memset(m->ddef, 0, sizeof m->ddef);
    memset(m->qdef, 0, sizeof m->qdef);
    m->nbits_need = 0;
    w.m = m;
    w.bits = w.cur = bits;
    w.t1 = t1;
    rc = run(&w, &r);
    if (rc != DFP_OK) return rc;
    memcpy(p, w.P, sizeof w.P);
    memcpy(d, w.D, sizeof w.D);
    memcpy(q, w.Q, sizeof w.Q);
    *ret = r;
    return DFP_OK;
}
