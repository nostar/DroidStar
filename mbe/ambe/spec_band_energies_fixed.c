/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_band_energies_fixed.h"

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

struct band { int16_t a, b, ws, we; };

static int band_at(int16_t t0, int k, struct band *bd)
{
    int64_t step = (int64_t)t0 * 16;
    int64_t start = w40(step / 2 + step + 0x8000 + 2 * (int64_t)k * step);
    int64_t end = w40(start + step);
    int16_t b = hi16(end);
    bd->a = hi16(start);
    bd->b = b > 127 ? 127 : b;
    bd->ws = (int16_t)((uint16_t)((uint64_t)start & 0xFFFFu) >> 1);
    bd->we = (int16_t)((uint16_t)((uint64_t)end & 0xFFFFu) >> 1);
    return bd->a < 0 || bd->b - bd->a < 2;
}

int spec_band_energies_fixed_reads(int16_t t0, int16_t nb, uint8_t used[SBEF_BINS])
{
    struct band bd;
    int k, i;
    for (i = 0; i < SBEF_BINS; i++) used[i] = 0;
    if (nb < 1) return 1;
    for (k = 0; k < nb; k++) {
        if (band_at(t0, k, &bd)) return 1;
        for (i = bd.a; i <= bd.b; i++) used[i] = 1;
    }
    return 0;
}

static int64_t frac_hi(int32_t x, int16_t w) { return 2 * (int64_t)(int16_t)(uint16_t)((uint32_t)x >> 16) * w; }
static int64_t frac_lo(int32_t x, int16_t w) { return (2 * (int64_t)w * (int64_t)((uint32_t)x & 0xFFFFu)) >> 16; }

int spec_band_energies_fixed(int32_t mant[], int16_t exp[], const int32_t spec[SBEF_BINS],
                             int16_t t0, int16_t nb)
{
    struct band bd;
    int16_t h = (int16_t)(uint16_t)((uint32_t)(hi16(((int64_t)t0 * 16) >> 1) + 1) & 0xFFFFu);
    int cnt = (1 < h) + (2 < h) + (4 < h) + (8 < h);
    int k, i;
    uint8_t used[SBEF_BINS];
    if (spec_band_energies_fixed_reads(t0, nb, used)) return 1;
    for (k = 0; k < nb; k++) {
        int64_t sum, m;
        int16_t ne;
        band_at(t0, k, &bd);
        sum = w40(frac_hi(spec[bd.a], bd.ws) + frac_lo(spec[bd.a], bd.ws));
        sum = w40((int64_t)spec[bd.a] - sum) >> cnt;
        for (i = bd.a + 1; i < bd.b; i++) sum = w40(sum + ((int64_t)spec[i] >> cnt));
        sum = w40(sum + (frac_hi(spec[bd.b], bd.we) >> cnt));
        sum = w40(sum + (frac_lo(spec[bd.b], bd.we) >> cnt));
        m = mant40(sum, &ne);
        mant[k] = (int32_t)(uint32_t)((uint64_t)m & 0xFFFFFFFFu);
        exp[k] = (int16_t)(uint16_t)((uint32_t)(ne + cnt) & 0xFFFFu);
    }
    return 0;
}
