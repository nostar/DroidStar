/* SPDX-License-Identifier: GPL-3.0-or-later */

#include <string.h>
#include "enc_voice_frame_quantize.h"
#include "enc_vuv_pitch_final.h"
#include "vuv_decide_mask.h"
#include "pitch_select_final.h"
#include "quant_pitch_encode.h"
#include "quant_vuv_encode.h"
#include "quant_vuv_search.h"
#include "dec_pitch_frame_type.h"
#include "bits_write_field.h"
#include "util_fill16.h"
#include "spec_frame_log_amps.h"
#include "spec_harmonic_log_amps.h"
#include "enc_quant_gain_spectrum.h"
#include "spec_pred_resample.h"
#include "quant_params_init.h"
#include "tab_vuv_sizes.h"

#define EVFQ_PITCH_BITS 7
#define EVFQ_VUV_BITS   4
#define EVFQ_VUV_MODE   4
#define EVFQ_VUV_SIZE   7
#define EVFQ_VUV_N      (tab_vuv_sizes[1])
#define EVFQ_B0_VOICE   64
static const int16_t b0_special = 34;

struct evfq_work {
    uint16_t st[ENC_ST_WORDS], p0[DP_WORDS], p1[DP_WORDS];
    uint8_t sv[ENC_ST_WORDS], sd[ENC_ST_WORDS], p0v[DP_WORDS], p0d[DP_WORDS], p1v[DP_WORDS], p1d[DP_WORDS];
    int miss;
};

struct evfq_ctx {
    struct evfq_work W;
    struct evfq_io *IO;
};

static int want(struct evfq_ctx *c, const uint8_t *v, uint8_t *need, int off, int n)
{
    int i, ok = 1;
    for (i = 0; i < n; i++)
        if (!v[off + i]) { need[off + i] = 1; ok = 0; }
    if (!ok) c->W.miss = 1;
    return ok;
}

static int want_st(struct evfq_ctx *c, int off, int n) { return want(c, c->W.sv, c->IO->st_need, off, n); }
static int want_pt(struct evfq_ctx *c, int off, int n) { return want(c, c->IO->pt_valid, c->IO->pt_need, off, n); }

static void def_st(struct evfq_ctx *c, int off, int n)
{
    int i;
    for (i = 0; i < n; i++) c->W.sv[off + i] = c->W.sd[off + i] = 1;
}

static void def_p(uint8_t *v, uint8_t *d, int off, int n)
{
    int i;
    for (i = 0; i < n; i++) v[off + i] = d[off + i] = 1;
}

static uint32_t pt32(struct evfq_ctx *c, int k)
{
    return ((uint32_t)c->IO->pt[k] << 16) | c->IO->pt[k + 1];
}

static int ptr_ok(struct evfq_ctx *c, int k, int off)
{
    return pt32(c, k) == c->IO->st_addr + (uint32_t)off;
}

static int vuv_pitch(struct evfq_ctx *c, int t, uint16_t *p, uint8_t *pv, uint8_t *pd, int16_t *m, int16_t *w, int16_t *dest)
{
    int16_t at[VUV_BANDS], bc[VUV_BANDS] = { 0 }, bl[VUV_BANDS] = { 0 }, bh[VUV_BANDS] = { 0 }, x[VUV_BANDS];
    int16_t val[PSF_CANDS] = { 0 }, sc[PSF_CANDS] = { 0 }, f0 = 0, level, prev, out;
    uint16_t mask;
    uint32_t vuv;
    unsigned known = 0;
    int rd, k, i, a_t = EPT_TO_A + 8 * t, b_c = EPT_TO_B + 8 * t, x0 = EPT_TO_X + EVP_X_OFFSET + 8 * t;
    if (!want_pt(c, EVP_B_PTR, EVP_PREV + 1) || !want_pt(c, EVP_X_PTR, 2) || !want_pt(c, EVP_MASK, 1)
        || !want_pt(c, EVP_LEVEL_HI, 2))
        return EVFQ_NEED;
    if (!ptr_ok(c, EVP_B_PTR, EPT_TO_B) || !ptr_ok(c, EVP_A_PTR, EPT_TO_A) || !ptr_ok(c, EVP_VAL_PTR, EPT_TO_VAL)
        || !ptr_ok(c, EVP_SCORE_PTR, EPT_TO_SCORE) || !ptr_ok(c, EVP_X_PTR, EPT_TO_X))
        return EVFQ_BAD;
    level = (int16_t)(uint16_t)(c->IO->pt[EVP_LEVEL_HI] - c->IO->pt[EVP_LEVEL_LO]);
    mask = c->IO->pt[EVP_MASK];
    prev = (int16_t)c->IO->pt[EVP_PREV];
    rd = vuv_decide_mask_reads(mask, (int16_t)t, 1, level);
    want_st(c, a_t, VUV_BANDS);
    if (rd & VUV_RD_CUR) want_st(c, b_c, VUV_BANDS);
    if (rd & VUV_RD_LO) want_st(c, b_c - 8, VUV_BANDS);
    if (rd & VUV_RD_HI) want_st(c, b_c + 8, VUV_BANDS);
    want_st(c, x0, VUV_BANDS);
    if (c->W.miss) return EVFQ_NEED;
    for (i = 0; i < VUV_BANDS; i++) {
        at[i] = (int16_t)c->W.st[a_t + i];
        x[i] = (int16_t)c->W.st[x0 + i];
        if (rd & VUV_RD_CUR) bc[i] = (int16_t)c->W.st[b_c + i];
        if (rd & VUV_RD_LO) bl[i] = (int16_t)c->W.st[b_c - 8 + i];
        if (rd & VUV_RD_HI) bh[i] = (int16_t)c->W.st[b_c + 8 + i];
    }
    while ((k = pitch_select_final_step(val, sc, known, prev, (int16_t)t, (int16_t)(1 - t), &out)) >= 0) {
        int off = k < PSF_CANDS ? EPT_TO_VAL + k : EPT_TO_SCORE + k - PSF_CANDS;
        if (!want_st(c, off, 1)) return EVFQ_NEED;
        if (k < PSF_CANDS) val[k] = (int16_t)c->W.st[off];
        else sc[k - PSF_CANDS] = (int16_t)c->W.st[off];
        known |= 1u << k;
    }
    enc_vuv_pitch_final(m, dest, w, &vuv, &f0, at, bc, bl, bh, x, val, sc, mask, (int16_t)t, level, prev);
    p[DP_VUV] = (uint16_t)(vuv >> 16);
    p[DP_VUV + 1] = (uint16_t)vuv;
    p[DP_F0] = (uint16_t)f0;
    def_p(pv, pd, DP_VUV, 2);
    def_p(pv, pd, DP_F0, 1);
    return EVFQ_OK;
}

static int ns_prepare(struct evfq_ctx *c, int j, uint32_t vuv, struct esas_ns *ns, int16_t *rec, int *sum_mix)
{
    int i, ra1, nb = EPT_TO_NS_STATE, lb = EPT_TO_NS_LEVEL;
    if (!want_pt(c, EPT_NS_MASK, 1) || !want_pt(c, EPT_NS_LEVEL, 6)) return EVFQ_NEED;
    if (!ptr_ok(c, EPT_NS_STATE, EPT_TO_NS_STATE) || !ptr_ok(c, EPT_NS_LEVEL, EPT_TO_NS_LEVEL) || pt32(c, EPT_NS_FN) != ESAS_NS_FN
        || j < 0 || j > 2)
        return EVFQ_BAD;
    ns->mask = c->IO->pt[EPT_NS_MASK];
    ra1 = enc_noise_suppress_reads_a1((int16_t)j, (int16_t)j, ns->mask);
    if (ra1) want_st(c, lb + j + 1, 1);
    want_st(c, lb + j + 2, 2);
    want_st(c, nb + ENS_GAIN, 1);
    want_st(c, nb + ENS_SPEC_EXP, 1);
    want_st(c, nb + ENS_NOISE_EXP + 2 - j, 1);
    want_st(c, nb + ENS_SPEC, 32);
    want_st(c, nb + ENS_HIST1, 32);
    want_st(c, nb + ENS_HIST2, 32);
    want_st(c, nb + ENS_NOISE + 32 * (2 - j), 32);
    if (c->W.miss) return EVFQ_NEED;
    for (i = 0; i < ENS_WORDS; i++) rec[i] = (int16_t)c->W.st[nb + i];
    ns->st = rec;
    ns->lvl[0] = ra1 ? (int16_t)c->W.st[lb + j + 1] : 0;
    ns->lvl[1] = (int16_t)c->W.st[lb + j + 2];
    ns->lvl[2] = (int16_t)c->W.st[lb + j + 3];
    *sum_mix = (vuv & 0x55555555u) == 0 || (ra1 && (int16_t)(((int32_t)ns->lvl[0] + ns->lvl[1]) >> 1) < -2048);
    return EVFQ_OK;
}

static void ns_commit(struct evfq_ctx *c, const int16_t *rec, int sum_mix)
{
    int i, nb = EPT_TO_NS_STATE;
    c->W.st[nb + ENS_GAIN] = (uint16_t)rec[ENS_GAIN];
    def_st(c, nb + ENS_GAIN, 1);
    if (sum_mix) {
        for (i = 0; i < 32; i++) c->W.st[nb + ENS_SPEC + i] = (uint16_t)rec[ENS_SPEC + i];
        def_st(c, nb + ENS_SPEC, 32);
    }
    c->W.st[nb + ENS_SPEC_EXP] = (uint16_t)rec[ENS_SPEC_EXP];
    def_st(c, nb + ENS_SPEC_EXP, 1);
    for (i = 0; i < 30; i++) {
        c->W.st[nb + ENS_HIST1 + i] = (uint16_t)rec[ENS_HIST1 + i];
        c->W.st[nb + ENS_HIST2 + i] = (uint16_t)rec[ENS_HIST2 + i];
    }
    def_st(c, nb + ENS_HIST1, 30);
    def_st(c, nb + ENS_HIST2, 30);
}

static int amps_stage(struct evfq_ctx *c, int j, uint16_t *p, uint8_t *pv, uint8_t *pd, uint8_t *pneed)
{
    int16_t rec[ENS_WORDS] = { 0 };
    uint16_t sil[EVFQ_SIL_WORDS] = { 0 };
    int32_t spec[SFLA_BINS] = { 0 };
    struct esas_ns ns, *nsp = 0;
    int16_t n = (int16_t)p[DP_L], f0 = (int16_t)p[DP_F0], e0 = 0, off = 0, level = 0;
    uint32_t vuv = ((uint32_t)p[DP_VUV] << 16) | p[DP_VUV + 1];
    int i, rc, amps = j == 0, sil_frame = amps && (int16_t)p[DP_MODE] == 2, nread = 0, nwrite = 0, first, last;
    int sum_mix = 0, floor = 0, lo, hi;
    if (amps && (n < 0 || n > DP_NAMP)) return EVFQ_BAD;
    if (amps && !sil_frame) {
        if (!want_pt(c, EPT_OFFSET, 1) || !want_pt(c, EPT_SPEC, 4)) return EVFQ_NEED;
        if (!ptr_ok(c, EPT_SPEC, EPT_TO_SPEC) || !ptr_ok(c, EPT_EXP, EPT_TO_EXP) || f0 < 0) return EVFQ_BAD;
        off = (int16_t)c->IO->pt[EPT_OFFSET];
        spec_frame_log_amps_span(f0, n, vuv, &nread, &nwrite);
        floor = (vuv & SFLA_FLOOR_BIT) != 0;
        want_st(c, EPT_TO_EXP, 1);
        if (spec_harmonic_log_amps_span(f0, n, &first, &last)) want_st(c, EPT_TO_SPEC + 2 * first, 2 * (last - first + 1));
        for (i = n; i < nread; i++)
            if (!pv[DP_AMP + i]) { pneed[DP_AMP + i] = 1; c->W.miss = 1; }
        if (floor) want_st(c, ENC_ST_QP + QP_W42, 1);
        if (c->W.miss) return EVFQ_NEED;
        e0 = (int16_t)c->W.st[EPT_TO_EXP];
        if (spec_harmonic_log_amps_span(f0, n, &first, &last))
            for (i = first; i <= last; i++)
                spec[i] = (int32_t)(((uint32_t)c->W.st[EPT_TO_SPEC + 2 * i] << 16) | c->W.st[EPT_TO_SPEC + 2 * i + 1]);
        if (floor) level = (int16_t)c->W.st[ENC_ST_QP + QP_W42];
    } else if (sil_frame) {
        if (n > EVFQ_SIL_WORDS - 1) return EVFQ_BAD;
        if (!want(c, c->IO->sil_valid, c->IO->sil_need, 1, n)) return EVFQ_NEED;
        for (i = 1; i <= n; i++) sil[i] = c->IO->sil[i];
        nwrite = n;
    }
    if (!want_pt(c, EPT_NS_ON, 1)) return EVFQ_NEED;
    if (c->IO->pt[EPT_NS_ON]) {
        if (amps && enc_noise_suppress_log_range(f0, n, &lo, &hi) && (lo < 0 || hi + 1 > ENS_GAINS - 1))
            return EVFQ_BAD;
        rc = ns_prepare(c, j, vuv, &ns, rec, &sum_mix);
        if (rc != EVFQ_OK) return rc;
        nsp = &ns;
    }
    enc_spec_amps_stage(p, (int16_t)j, sil, spec, e0, off, &level, nsp);
    if (amps) def_p(pv, pd, DP_AMP, nwrite);
    if (floor) {
        c->W.st[ENC_ST_QP + QP_W42] = (uint16_t)level;
        def_st(c, ENC_ST_QP + QP_W42, 1);
    }
    if (nsp) ns_commit(c, rec, sum_mix);
    return EVFQ_OK;
}

static int gain_spectrum(struct evfq_ctx *c, uint16_t **cur)
{
    uint16_t q[QP_WORDS];
    static const int qw[] = { QP_W9, QP_MODE, QP_VUV, QP_VUV + 1, QP_W43, QP_L, QP_F0, QP_REPEAT };
    uint8_t need[QP_NAMP] = { 0 };
    int16_t l = (int16_t)c->W.p0[DP_L], lp;
    int i, qb = ENC_ST_QP;
    if (l < 9 || l > DP_NAMP) return EVFQ_BAD;
    if (!want_st(c, qb + QP_L, 1)) return EVFQ_NEED;
    lp = (int16_t)c->W.st[qb + QP_L];
    if (lp < 0 || lp > QP_NAMP) return EVFQ_BAD;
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
    if ((int16_t)c->W.p0[DP_MODE] == 1 && !c->W.p0v[DP_W7]) { c->IO->p0_need[DP_W7] = 1; c->W.miss = 1; }
    if (c->W.miss) return EVFQ_NEED;
    for (i = 0; i < QP_WORDS; i++) q[i] = c->W.st[qb + i];
    if (enc_quant_gain_spectrum((int16_t *)c->W.p0, q, 0, 0, 0, cur) < 0) return EVFQ_BAD;
    def_p(c->W.p0v, c->W.p0d, DP_AMP, DP_NAMP);
    for (i = 0; i < (int)(sizeof qw / sizeof qw[0]); i++) {
        c->W.st[qb + qw[i]] = q[qw[i]];
        def_st(c, qb + qw[i], 1);
    }
    for (i = 0; i < QP_NAMP; i++) c->W.st[qb + QP_AMP + i] = q[QP_AMP + i];
    def_st(c, qb + QP_AMP, QP_NAMP);
    return EVFQ_OK;
}

static int run(struct evfq_ctx *c, int16_t type, uint16_t *bits)
{
    int16_t m[2 * VUV_BANDS] = { 0 }, w[2 * VUV_BANDS] = { 0 }, dest[2 * VUV_BANDS] = { 0 };
    int16_t f0, l, x = 0, b0, v = 0, idx, t0;
    uint16_t *cur = bits;
    int rc;
    if (type != QPE_FRAME_VOICE && type != QPE_FRAME_SILENCE) return EVFQ_BAD;
    util_fill16(bits, 0, EVFQ_FRAME_BITS);
    c->W.p1[DP_MODE] = c->W.p0[DP_MODE] = (uint16_t)type;
    c->W.p1[DP_W1] = c->W.p0[DP_W1] = 255;
    def_p(c->W.p0v, c->W.p0d, DP_MODE, 2);
    def_p(c->W.p1v, c->W.p1d, DP_MODE, 2);
    if (type == QPE_FRAME_VOICE) {
        rc = vuv_pitch(c, 1, c->W.p1, c->W.p1v, c->W.p1d, m + VUV_BANDS, w + VUV_BANDS, dest + VUV_BANDS);
        if (rc != EVFQ_OK) return rc;
        rc = vuv_pitch(c, 0, c->W.p0, c->W.p0v, c->W.p0d, m, w, dest);
        if (rc != EVFQ_OK) return rc;
    }
    f0 = (int16_t)c->W.p0[DP_F0];
    l = (int16_t)c->W.p0[DP_L];
    idx = quant_pitch_encode(type, EVFQ_PITCH_BITS, QPE_L_GAIN_DSTAR, &f0, &l, &x);
    c->W.p0[DP_F0] = (uint16_t)f0;
    c->W.p0[DP_L] = (uint16_t)l;
    def_p(c->W.p0v, c->W.p0d, DP_L, 1);
    def_p(c->W.p0v, c->W.p0d, DP_F0, 1);
    b0 = idx;
    if (type != QPE_FRAME_SILENCE) {
        uint32_t mask = 0, pat = 0, prev;
        if (!want_st(c, ENC_ST_QP + QP_VUV, 2)) return EVFQ_NEED;
        prev = ((uint32_t)c->W.st[ENC_ST_QP + QP_VUV] << 16) | c->W.st[ENC_ST_QP + QP_VUV + 1];
        if (quant_vuv_encode(&mask, &pat, &v, type, EVFQ_VUV_MODE, EVFQ_VUV_SIZE, prev, m, w, dest))
            return EVFQ_BAD;
        c->W.p1[DP_VUV] = (uint16_t)(mask >> 16);
        c->W.p1[DP_VUV + 1] = (uint16_t)mask;
        c->W.p0[DP_VUV] = (uint16_t)(pat >> 16);
        c->W.p0[DP_VUV + 1] = (uint16_t)pat;
        if (v <= EVFQ_VUV_N) {
            b0 = v < EVFQ_VUV_N ? (int16_t)(v + EVFQ_B0_VOICE) : b0_special;
            v = 0;
            x = dec_pitch_frame_type(b0, EVFQ_PITCH_BITS, QPE_L_GAIN_DSTAR, &t0, &f0, &l);
            c->W.p0[DP_MODE] = (uint16_t)t0;
            c->W.p0[DP_F0] = (uint16_t)f0;
            c->W.p0[DP_L] = (uint16_t)l;
        } else {
            v = (int16_t)(v - EVFQ_VUV_N);
        }
    } else {
        c->W.p1[DP_VUV] = c->W.p1[DP_VUV + 1] = c->W.p0[DP_VUV] = c->W.p0[DP_VUV + 1] = 0;
    }
    def_p(c->W.p0v, c->W.p0d, DP_VUV, 2);
    def_p(c->W.p1v, c->W.p1d, DP_VUV, 2);
    bits_write_field(&cur, EVFQ_PITCH_BITS, (uint16_t)b0);
    bits_write_field(&cur, EVFQ_VUV_BITS, (uint16_t)v);
    rc = amps_stage(c, 1, c->W.p1, c->W.p1v, c->W.p1d, c->IO->p1_need);
    if (rc != EVFQ_OK) return rc;
    rc = amps_stage(c, 0, c->W.p0, c->W.p0v, c->W.p0d, c->IO->p0_need);
    if (rc != EVFQ_OK) return rc;
    rc = gain_spectrum(c, &cur);
    if (rc != EVFQ_OK) return rc;
    c->W.st[ENC_ST_QP + QP_W2] = (uint16_t)x;
    def_st(c, ENC_ST_QP + QP_W2, 1);
    return EVFQ_OK;
}

int enc_voice_frame_quantize(struct evfq_io *io, int16_t type)
{
    struct evfq_ctx ctx, *c = &ctx;
    uint16_t bits[EVFQ_FRAME_BITS];
    int i, rc;
    memset(c, 0, sizeof *c);
    c->IO = io;
    memcpy(c->W.st, io->st, sizeof c->W.st);
    memcpy(c->W.sv, io->st_valid, sizeof c->W.sv);
    memcpy(c->W.p0, io->p0, sizeof c->W.p0);
    memcpy(c->W.p0v, io->p0_valid, sizeof c->W.p0v);
    memcpy(c->W.p1, io->p1, sizeof c->W.p1);
    memcpy(c->W.p1v, io->p1_valid, sizeof c->W.p1v);
    memset(c->W.sd, 0, sizeof c->W.sd);
    memset(c->W.p0d, 0, sizeof c->W.p0d);
    memset(c->W.p1d, 0, sizeof c->W.p1d);
    memset(io->st_need, 0, sizeof io->st_need);
    memset(io->p0_need, 0, sizeof io->p0_need);
    memset(io->p1_need, 0, sizeof io->p1_need);
    memset(io->pt_need, 0, sizeof io->pt_need);
    memset(io->sil_need, 0, sizeof io->sil_need);
    c->W.miss = 0;
    for (i = 0; i < ENC_ST_WORDS; i++) if (!c->W.sv[i]) c->W.st[i] = 0;
    rc = run(c, type, bits);
    if (rc != EVFQ_OK) return rc;
    memcpy(io->st, c->W.st, sizeof c->W.st);
    memcpy(io->st_def, c->W.sd, sizeof c->W.sd);
    memcpy(io->p0, c->W.p0, sizeof c->W.p0);
    memcpy(io->p0_def, c->W.p0d, sizeof c->W.p0d);
    memcpy(io->p1, c->W.p1, sizeof c->W.p1);
    memcpy(io->p1_def, c->W.p1d, sizeof c->W.p1d);
    memcpy(io->bits, bits, sizeof bits);
    return EVFQ_OK;
}
