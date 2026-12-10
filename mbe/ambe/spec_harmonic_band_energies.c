/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_harmonic_band_energies.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)w40(v) >> 16) & 0xFFFFu); }

static int64_t mant40(int64_t v, int16_t *nexp)
{
    uint64_t u = (uint64_t)w40(v) & 0xFFFFFFFFFFull;
    unsigned sg = (unsigned)((u >> 39) & 1u);
    int n = 0, b, e;
    if (v == 0) { *nexp = (int16_t)-32768; return 0; }
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sg; b--) n++;
    e = n - 8;
    *nexp = (int16_t)-e;
    return e >= 0 ? w40((int64_t)((uint64_t)v << e)) : v >> -e;
}

static int64_t pos_at(int16_t f0, int k)
{
    int64_t step = (int64_t)f0 * 32;
    return w40((step >> 1) + 0x8000 + (int64_t)k * step);
}

static int16_t wgt(int64_t p) { return (int16_t)((uint16_t)((uint64_t)p & 0xFFFFu) >> 1); }

static int64_t frac(int32_t x, int16_t w)
{
    int64_t h = 2 * (int64_t)(int16_t)(uint16_t)((uint32_t)x >> 16) * w;
    return w40(h + ((2 * (int64_t)w * (int64_t)((uint32_t)x & 0xFFFFu)) >> 16));
}

int spec_harmonic_band_energies_reads(int16_t f0, uint8_t used[SHBE_BINS], int *nbands)
{
    int k, i;
    for (i = 0; i < SHBE_BINS; i++) used[i] = 0;
    for (k = 0; k == 0 || hi16(pos_at(f0, k + 1)) < 128; k++) {
        int16_t a = hi16(pos_at(f0, k)), b = hi16(pos_at(f0, k + 1));
        if (a < 0 || b > 127 || b - a < 2 || k >= SHBE_MAX_BANDS) return 1;
        for (i = a; i <= b; i++) used[i] = 1;
    }
    *nbands = k;
    return 0;
}

int spec_harmonic_band_energies(int32_t mant[SHBE_MAX_BANDS], int16_t exp[SHBE_MAX_BANDS],
                                const int32_t spec[SHBE_BINS], int16_t f0)
{
    uint8_t used[SHBE_BINS];
    int16_t h = (int16_t)(uint16_t)((uint32_t)(hi16((int64_t)f0 * 32) + 1) & 0xFFFFu);
    int cnt = (1 < h) + (2 < h) + (4 < h) + (8 < h);
    int nb, k, i;
    if (spec_harmonic_band_energies_reads(f0, used, &nb)) return -1;
    for (k = 0; k < nb; k++) {
        int64_t p = pos_at(f0, k), q = pos_at(f0, k + 1), sum, m;
        int16_t a = hi16(p), b = hi16(q), ne;
        sum = w40((int64_t)spec[a] - frac(spec[a], wgt(p))) >> cnt;
        for (i = a + 1; i < b; i++) sum = w40(sum + ((int64_t)spec[i] >> cnt));
        sum = w40(sum + (frac(spec[b], wgt(q)) >> cnt));
        m = mant40(sum, &ne);
        mant[k] = (int32_t)(uint32_t)((uint64_t)m & 0xFFFFFFFFu);
        exp[k] = (int16_t)(uint16_t)((uint32_t)(ne + cnt) & 0xFFFFu);
    }
    return nb;
}
