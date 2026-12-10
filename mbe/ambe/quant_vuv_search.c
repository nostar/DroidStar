/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_vuv_search.h"
#include "tab_vuv_sizes.h"
#include "tab_vuv_patterns.h"
#include "tab_vuv_mask4.h"
#include "tab_vuv_mask5.h"
#include "tab_vuv_mask6.h"
#include "tab_vuv_mask8.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u | ~0xFFFFFFFFFFull) : (int64_t)u;
}

static int64_t s32(int64_t v) { return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu); }

static int64_t op17(int64_t v)
{
    uint32_t u = (uint32_t)(((uint64_t)v >> 16) & 0x1FFFFu);
    return (u & 0x10000u) ? (int64_t)u - 0x20000 : (int64_t)u;
}

static int64_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

static int64_t sfts(int64_t v, int n)
{
    v = s32(v);
    return n < 0 ? v >> -n : w40((int64_t)((uint64_t)v << n));
}

static int64_t fmul(int64_t a, int64_t b) { return w40(2 * a * b); }

int quant_vuv_search(int16_t *best, const int16_t x[QVS_BANDS], const int16_t y[QVS_BANDS],
                     const int16_t w[QVS_BANDS], int16_t mode, int16_t size_mode, uint32_t prev)
{
    int32_t cost0[QVS_BANDS], cost1[QVS_BANDS], cost2[QVS_BANDS];
    const uint16_t *tab;
    int i, j, k, n, stride, count, size;
    int64_t minerr = 0x7FFFFFFF, acc;
    uint16_t idx = 0;
    uint32_t p;

    if (size_mode < 6 || size_mode > 9 || mode < 0 || mode > 8) return 1;
    n = tab_vuv_sizes[size_mode - 6];
    stride = size_mode >= 7 ? 2 : 4;
    count = 1 << mode;
    switch (mode) {
    case 4: tab = tab_vuv_mask4; size = TAB_VUV_MASK4_N; break;
    case 5: tab = tab_vuv_mask5; size = TAB_VUV_MASK5_N; break;
    case 6: tab = tab_vuv_mask6; size = TAB_VUV_MASK6_N; break;
    default: tab = tab_vuv_mask8; size = TAB_VUV_MASK8_N; break;
    }
    if (count > size || (n - 1) * stride + 1 >= TAB_VUV_PATTERNS_N) return 1;

    for (i = 0; i < QVS_BANDS; i++) {
        int64_t xv = x[i], yv = y[i], wv = w[i], d, xx, yy, a;
        d = w40(0x7FFF0000LL - xv * 65536);
        d = fmul(op17(d), op17(d));
        cost1[i] = (int32_t)s32(sfts(fmul(wv, op17(d)), -4));

        xx = fmul(xv, xv);
        d = w40(0x7FFF0000LL - yv * 65536);
        d = fmul(op17(d), op17(d));
        a = w40(sfts(xx, -16) + sfts(fmul(hi16(w40(0x7FFFFFFFLL - xx)), op17(d)), -17));
        cost2[i] = (int32_t)s32(sfts(fmul(wv, op17(sfts(a, 16))), -4));

        yy = fmul(yv, yv);
        a = w40(sfts(xx, -16) + sfts(fmul(hi16(w40(0x7FFFFFFFLL - xx)), op17(yy)), -17));
        cost0[i] = (int32_t)s32(sfts(fmul(wv, op17(sfts(a, 16))), -4));
    }

    for (k = 0; k < n; k++) {
        uint32_t e = ((uint32_t)tab_vuv_patterns[k * stride] << 16) | tab_vuv_patterns[k * stride + 1];
        int64_t c = (int32_t)e;
        acc = 0;
        for (j = 0; j < QVS_BANDS; j++) {
            int code = (int)(c & 3);
            c = sfts(c, -2);
            acc = w40(acc + (code == 2 ? cost2[15 - j] : cost0[15 - j]));
        }
        if (s32(acc) < s32(minerr)) { idx = (uint16_t)k; minerr = acc; }
    }
    minerr = s32(minerr);

    p = prev & 0x5555u;
    for (k = 0; k < count; k++) {
        uint32_t v = tab[k], xr = v ^ p;
        int64_t c = (int64_t)((v << 16) | (v & p) | ((xr << 2) & xr));
        acc = 0;
        for (j = 0; j < QVS_BANDS; j++) {
            int code = (int)(c & 3);
            c = sfts(c, -2);
            acc = w40(acc + (code == 1 ? cost1[15 - j] : cost0[15 - j]));
        }
        if (s32(w40(acc - minerr)) < 0) { idx = (uint16_t)(n + k); minerr = s32(acc); }
    }
    *best = (int16_t)idx;
    return 0;
}
