/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_voiced_synth.h"
#include "fix_div_norm.h"
#include "fix_float_sub.h"
#include "dec_phase_advance.h"
#include "dec_voiced_osc_bank.h"
#include "dec_amp_envelope_table.h"
#include "dec_voiced_harmonic_synth.h"
#include "dec_ramp_mac32.h"
#include "dec_ramp_mac_hi.h"
#include "dec_harmonic_ifft.h"
#include "dec_halve_state.h"
#include "dec_double_state.h"

#define VUV_VOICED_MASK 0x55555555u
#define CLASS_FROM_START  2
#define CLASS_VOICED    1
#define POS_BIAS        0x100000

static int32_t rd_dbl(const uint16_t *w) { return (int32_t)(((uint32_t)w[0] << 16) | w[1]); }

static void wr_dbl(uint16_t *w, int32_t v)
{
    w[0] = (uint16_t)((uint32_t)v >> 16);
    w[1] = (uint16_t)v;
}

static int16_t hi16(int32_t v) { return (int16_t)(uint16_t)((uint32_t)v >> 16); }

static int exp32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

static int16_t norm_hi(int32_t v, int e) { return hi16((int32_t)((uint32_t)v << e)); }

static int voiced(const uint16_t *p) { return (rd_dbl(p + DP_VUV) & (int32_t)VUV_VOICED_MASK) != 0; }

static int tcount(int32_t t)
{
    t = (int16_t)(uint16_t)t;
    return t > 31 ? 31 : t < -32 ? -32 : (int)t;
}

static int harmonic_fits(int16_t pos_m, int16_t pos_e, int16_t ratio, int16_t shift_in)
{
    struct dec_vh_plan h;
    int m;
    if (!dec_voiced_harmonic_plan(&h, pos_m, pos_e, ratio, shift_in)) return 0;
    m = h.n_in + h.n_flat + h.n_out;
    return m == 0 || (h.start >= 0 && h.start + m <= DVS_BUF_N);
}

static int harmonic(int32_t *buf, int16_t pos_m, int16_t pos_e, int16_t ratio, int16_t shift_in,
                    const uint16_t *tab)
{
    return harmonic_fits(pos_m, pos_e, ratio, shift_in)
           && dec_voiced_harmonic_synth(buf, pos_m, pos_e, ratio, shift_in, (const int16_t *)tab);
}

static int osc_bank(int32_t *buf, int32_t c, int16_t a0, int16_t a1, int16_t b, int count, int16_t ratio,
                    int16_t shift_in, const uint16_t *tab, int16_t *last_m, int16_t *last_e)
{
    int16_t mant[DEC_OSC_BANK_MAX], expo[DEC_OSC_BANK_MAX];
    int k;
    if (count < 1 || count > DEC_OSC_BANK_MAX || dec_amp_envelope_table(c, a0, a1, b, count, mant, expo) != 0)
        return 0;
    for (k = 0; k < count; k++)
        if (!harmonic_fits(mant[k], expo[k], ratio, shift_in)) return 0;
    return dec_voiced_osc_bank(buf, c, a0, a1, b, count, ratio, shift_in, (const int16_t *)tab, last_m, last_e);
}

static int table_from_class(uint16_t *vs, const uint16_t *cur, const int16_t *cls, int start, int16_t sel)
{
    int end = (int16_t)cur[DP_L];
    int16_t blk, n;
    if (start < end && (start < 0 || end > DP_NAMP)) return -1;
    n = dec_harmonic_ifft((int16_t *)(vs + DVS_TAB), &blk, (const int16_t *)(cur + DP_AMP),
                          (const int16_t *)(vs + DVS_HPHASE), cls, start, end, sel,
                          (int16_t)(uint16_t)(0u - cur[DP_F0]), (int16_t)cur[DP_W42]);
    vs[DVS_BLK_EXP] = (uint16_t)blk;
    return n;
}

static int float_sub_ok(int16_t m1, int16_t e1, int16_t m2, int16_t e2)
{
    int32_t d = (int32_t)e2 - e1, wd = (int16_t)(uint16_t)d, nwd = (int16_t)(uint16_t)(-wd);
    return !(m1 != 0 && m2 != 0 && wd < 32 && nwd < 32 && (d >= 32 || d <= -32 || e1 == 32767 || e2 == 32767));
}

int dec_voiced_synth_plan(struct dec_vs_plan *p, const uint16_t vs[DVS_WORDS], const uint16_t cur[DP_WORDS],
                          const uint16_t prev[DP_WORDS], int n, int16_t level)
{
    int32_t nl = (int32_t)n * 65536, q;
    int e, ef, el, sh;
    int16_t qe;
    int64_t v;
    if (n < DVS_MIN_N || n > DVS_MAX_N) return 0;
    p->vprev = voiced(prev);
    p->vcur = voiced(cur);

    e = exp32(nl);
    p->n_m = norm_hi(nl, e);
    p->n_e = (int16_t)(15 - e);
    p->r_m = fix_div_norm(0x40000000, p->n_m, 1, p->n_e, &p->r_e);

    p->phase0 = rd_dbl(vs + DVS_PHASE);
    p->phase = dec_phase_advance((int16_t)prev[DP_F0], (int16_t)cur[DP_F0], (int16_t)p->vprev, (int16_t)p->vcur,
                                 (int16_t)n, p->phase0, &p->sel, &p->diff, &p->halved, &p->doubled);
    p->count = hi16(p->phase);

    ef = exp32((int32_t)(int16_t)cur[DP_F0] * 65536);
    el = exp32((int32_t)level * 65536);
    q = fix_div_norm((int32_t)((uint32_t)(uint16_t)level << (16 + el)),
                     norm_hi((int32_t)(int16_t)cur[DP_F0] * 65536, ef),
                     (int16_t)(-4 - el), (int16_t)(-4 - ef), &qe);
    sh = tcount((int32_t)qe - 15);
    v = (int64_t)q * 65536;
    v = sh >= 0 ? (int64_t)(int32_t)(uint32_t)((uint64_t)v << sh) : v >> -sh;
    p->start = (int16_t)(uint16_t)((uint64_t)(v + 0x8000) >> 16);
    return 1;
}

int dec_voiced_synth(int32_t *out, int n, uint16_t vs[DVS_WORDS], const uint16_t cur[DP_WORDS],
                     const uint16_t prev[DP_WORDS], const int16_t *cls, int16_t level)
{
    struct dec_vs_plan p;
    int32_t buf[DVS_BUF_N], c, ph, pos;
    int16_t last_m, last_e, sel, diff, f0 = (int16_t)cur[DP_F0], qm, qe;
    int k, e, placed;

    if (!dec_voiced_synth_plan(&p, vs, cur, prev, n, level)) return 0;
    last_m = (int16_t)vs[DVS_POS_M];
    last_e = (int16_t)vs[DVS_POS_E];
    c = p.phase0;
    ph = p.phase;
    sel = p.sel;
    diff = p.diff;

    for (k = 0; k < DVS_HIST_N / 2; k++) buf[k] = rd_dbl(vs + DVS_HIST + 2 * k);
    for (; k < DVS_BUF_N; k++) buf[k] = 0;
    if (p.vprev && p.count > 0
        && !osc_bank(buf, c, sel, diff, (int16_t)n, p.count, (int16_t)prev[DP_F0], (int16_t)vs[DVS_BLK_EXP],
                     vs + DVS_TAB, &last_m, &last_e))
        return 0;
    dec_ramp_mac32(out, buf, n, p.r_m, p.r_e);

    for (k = 0; k < DVS_BUF_N; k++) buf[k] = 0;
    placed = table_from_class(vs, cur, cls, p.start, CLASS_FROM_START);
    if (placed < 0) return 0;
    if (placed > 0) {
        pos = (int32_t)(int16_t)cur[DP_W7] * 256 + (int32_t)n * 65536 - POS_BIAS;
        e = exp32(pos);
        if (!harmonic(buf, norm_hi(pos, e), (int16_t)(15 - e), f0, (int16_t)vs[DVS_BLK_EXP], vs + DVS_TAB)) return 0;
    }
    if (p.vcur) {
        int32_t hist = rd_dbl(vs + DVS_PHASE);
        int16_t count;

        if (p.halved) {
            if (dec_double_state(&hist, &ph, (int16_t)prev[DP_F0], &diff, &sel, &c, &qm, &qe)) {
                vs[DVS_POS_M] = (uint16_t)qm;
                vs[DVS_POS_E] = (uint16_t)qe;
            }
        } else if (p.doubled)
            dec_halve_state(&hist, &ph, &diff, &sel, &c);
        wr_dbl(vs + DVS_PHASE, hist);
        count = hi16(ph);
        if (table_from_class(vs, cur, cls, 0, CLASS_VOICED) < 0) return 0;
        if (!harmonic(buf, (int16_t)vs[DVS_POS_M], (int16_t)vs[DVS_POS_E], f0, (int16_t)vs[DVS_BLK_EXP], vs + DVS_TAB))
            return 0;
        if (count > 0
            && !osc_bank(buf, c, sel, diff, (int16_t)n, count, f0, (int16_t)vs[DVS_BLK_EXP], vs + DVS_TAB,
                         &last_m, &last_e))
            return 0;
    }

    wr_dbl(vs + DVS_PHASE, (int32_t)((int64_t)ph - (int64_t)hi16(ph) * 65536));
    dec_ramp_mac_hi(out, buf, n, p.r_m, p.r_e);
    for (k = 0; k < DVS_HIST_N / 2; k++) wr_dbl(vs + DVS_HIST + 2 * k, buf[n + k]);

    if (!p.vprev && !p.vcur) {
        vs[DVS_POS_M] = 0;
        vs[DVS_POS_E] = 0;
    } else {
        if (!float_sub_ok(last_m, last_e, p.n_m, p.n_e)) return 0;
        vs[DVS_POS_M] = (uint16_t)fix_float_sub(last_m, last_e, p.n_m, p.n_e, &qe);
        vs[DVS_POS_E] = (uint16_t)qe;
    }
    return 1;
}
