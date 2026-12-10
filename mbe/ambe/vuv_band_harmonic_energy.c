/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_band_harmonic_energy.h"
#include "util_sum16.h"
#include "pitch_harmonic_band_sum.h"
#include "fix_float_gt.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int16_t mant_hi(int64_t v, int16_t *nexp)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sgn = (unsigned)((u >> 39) & 1u);
    int n = 0, b, e;
    int64_t m;
    v = w40(v);
    if (v == 0) { *nexp = (int16_t)0x8000; return 0; }
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sgn; b--) n++;
    e = n - 8;
    *nexp = (int16_t)(-e);
    if (e >= 0) m = w40((int64_t)(u << e));
    else m = v >= 0 ? v >> -e : -((-(v + 1)) >> -e) - 1;
    return (int16_t)(uint16_t)(((uint64_t)m >> 16) & 0xFFFFu);
}

static int16_t norm_hi(int32_t v, int16_t *shift)
{
    uint32_t u = (uint32_t)v;
    int n = 0, b;
    if (v == 0) { *shift = 0; return 0; }
    for (b = 30; b >= 0 && ((u >> b) & 1u) == (u >> 31); b--) n++;
    *shift = (int16_t)n;
    return (int16_t)(uint16_t)((u << n) >> 16);
}

static int16_t wadd(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a + (uint16_t)b); }

static int32_t tail_sum(const int16_t *band, int16_t off)
{
    int n = (int16_t)(uint16_t)(32u - (uint16_t)off);
    return n > 0 ? util_sum16(band + off, n) : 0;
}

int vuv_band_harmonic_energy_reads(int16_t f, int16_t off1, int16_t off2, uint8_t used[VUV_BAND_WORDS])
{
    uint8_t u[PHBS_MAX];
    int i, second = f > VUV_F0_SECOND;
    if (off1 < 0 || (second && off2 < 0)) return 1;
    for (i = 0; i < VUV_BAND_WORDS; i++) used[i] = 0;
    for (i = off1; i < VUV_BAND_WORDS; i++) used[i] = 1;
    if (pitch_harmonic_band_sum_reads(f, 5, 64, u)) return 1;
    for (i = 0; i < VUV_BAND_WORDS; i++) used[i] |= u[i];
    if (second) {
        for (i = off2; i < VUV_BAND_WORDS; i++) used[i] = 1;
        if (pitch_harmonic_band_sum_reads(f, 4, 64, u)) return 1;
        for (i = 0; i < VUV_BAND_WORDS; i++) used[i] |= u[i];
    }
    return 0;
}

int vuv_band_harmonic_energy(const int16_t band[VUV_BAND_WORDS], int16_t f, int16_t off1, int16_t off2,
                             int16_t *m_h, int16_t *e_h, int16_t *m_e, int16_t *e_e)
{
    int64_t h;
    int16_t x, mh1, eh1, me1, ee1;
    if (off1 < 0 || (f > VUV_F0_SECOND && off2 < 0)) return 1;
    me1 = norm_hi(tail_sum(band, off1), &x);
    ee1 = (int16_t)(uint16_t)(0u - (uint16_t)x);
    if (pitch_harmonic_band_sum(band, f, 5, 64, &h)) return 1;
    mh1 = mant_hi(h, &eh1);
    *m_h = mh1; *e_h = eh1; *m_e = me1; *e_e = ee1;
    if (f > VUV_F0_SECOND) {
        int16_t me2, xe2, mh2, xh2, p1, x1, p2, x2;
        me2 = mant_hi((int64_t)tail_sum(band, off2), &xe2);
        if (pitch_harmonic_band_sum(band, f, 4, 64, &h)) return 1;
        mh2 = mant_hi(h, &xh2);
        p1 = mant_hi(2 * (int64_t)mh2 * (int64_t)me1, &x1);
        p2 = mant_hi(2 * (int64_t)mh1 * (int64_t)me2, &x2);
        if (fix_float_gt(p1, wadd(wadd(xh2, ee1), x1), p2, wadd(wadd(xe2, eh1), x2))) {
            *m_h = mh2; *e_h = xh2; *m_e = me2; *e_e = xe2;
        }
    }
    return 0;
}
