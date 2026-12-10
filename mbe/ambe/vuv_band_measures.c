/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_band_measures.h"
#include "fix_div_norm.h"
#include "fix_one_minus_div.h"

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
    if (v == 0) { *nexp = (int16_t)0x8000; return 0; }
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sgn; b--) n++;
    e = n - 8;
    *nexp = (int16_t)(-e);
    if (e >= 0) m = w40((int64_t)(u << e));
    else m = v >= 0 ? v >> -e : -((-(v + 1)) >> -e) - 1;
    return (int16_t)(uint16_t)(((uint64_t)m >> 16) & 0xFFFFu);
}

static int16_t hi_round(uint32_t v)
{
    return (int16_t)(uint16_t)((v + 0x8000u) >> 16);
}

void vuv_band_edges(int16_t f0, int16_t l_max, int16_t first[VUV_BANDS], int16_t last[VUV_BANDS],
                    int *shift)
{
    int16_t e, q, width, start = 0;
    int sh, i, n = 0;
    uint32_t step, pos = 0;
    q = fix_div_norm(0x20000000, f0, -3, -4, &e);
    sh = (int16_t)(uint16_t)((uint16_t)e - 15u);
    if (sh > 31) sh = 31;
    if (sh < -32) sh = -32;
    {
        int32_t v = (int32_t)q * 65536;
        if (sh >= 0) step = (uint32_t)v << sh;
        else if (sh <= -31) step = v < 0 ? 0xFFFFFFFFu : 0u;
        else step = (uint32_t)(v >= 0 ? v >> -sh : ~((~v) >> -sh));
    }
    width = (int16_t)(uint16_t)((uint16_t)((3u * step) >> 16) + 1u);
    if (width >= 1) n++;
    if (width >= 2) n++;
    if (width >= 4) n++;
    *shift = n;
    for (i = 0; i < VUV_BANDS; i++) {
        int16_t end;
        pos += 2u * step;
        end = hi_round(pos);
        if (l_max < end) end = l_max;
        first[i] = start;
        last[i] = end;
        start = hi_round(pos - step);
    }
}

static int64_t band_sum(const int32_t *x, int first, int cnt, int shift)
{
    int64_t acc = 0;
    int k;
    for (k = 0; k <= cnt; k++) {
        int32_t v = x[first + k];
        acc = w40(acc + (v >= 0 ? v >> shift : -((-(int64_t)v - 1) >> shift) - 1));
    }
    return acc;
}

void vuv_band_measures(int16_t score_min[VUV_BANDS], const int32_t *num, int16_t e_num,
                       const int32_t *den, int16_t e_den, int16_t f0, int16_t l_max)
{
    int16_t first[VUV_BANDS], last[VUV_BANDS];
    int shift, i;
    uint16_t en, ed;
    vuv_band_edges(f0, l_max, first, last, &shift);
    en = (uint16_t)((uint16_t)e_num + (uint16_t)shift);
    ed = (uint16_t)((uint16_t)e_den + (uint16_t)shift);
    for (i = 0; i < VUV_BANDS; i++) {
        int16_t cnt = (int16_t)(uint16_t)((uint16_t)last[i] - (uint16_t)first[i]);
        int64_t sn = 0, sd = 0;
        int16_t xn, xd, mn, md, score;
        if (cnt >= 0) {
            sn = band_sum(num, first[i], cnt, shift);
            sd = band_sum(den, first[i], cnt, shift);
        }
        mn = mant_hi(sn, &xn);
        md = mant_hi(sd, &xd);
        score = fix_one_minus_div(mn, (int16_t)(uint16_t)(en + (uint16_t)xn),
                                  md, (int16_t)(uint16_t)(ed + (uint16_t)xd));
        if (score < score_min[i]) score_min[i] = score;
    }
}
