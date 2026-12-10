/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dct_forward.h"
#include "tab_cos_q15.h"
#include "tab_recip_q15.h"

static int64_t asr64(int64_t v, int k)
{
    if (k > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
}

static int lrsb40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sb = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sb; b--) n++;
    return n;
}

static int32_t hi17(int64_t v)
{
    uint32_t u = (uint32_t)(((uint64_t)v >> 16) & 0x1FFFFu);
    return (u & 0x10000u) ? (int32_t)u - 0x20000 : (int32_t)u;
}

static int block_shift(int n)
{
    if (n < 2) return 0;
    if (n <= 2) return -1;
    if (n <= 4) return -2;
    if (n <= 8) return -3;
    if (n <= 16) return -4;
    if (n <= 32) return -5;
    return -6;
}

void dct_forward(int16_t *x, int n, int k)
{
    int16_t buf[56];
    int K = k < n ? k : n, g = block_shift(n), j, m;
    int64_t inv = tab_recip_q15[n];
    for (m = 0; m < n; m++) buf[m] = x[m];
    for (j = 0; j < K; j++) {
        int64_t d = (int64_t)j * inv, ph = asr64(d, 1) + 64, acc = 0, y;
        int t = 0;
        for (m = 0; m < n; m++) {
            int idx = (int)(asr64(ph, 7) & 511);
            int64_t p = asr64(2 * (int64_t)tab_cos_q15[idx] * buf[m], -g);
            ph += d;
            acc = (int64_t)(int32_t)(uint32_t)((uint64_t)acc & 0xFFFFFFFFu) + p;
        }
        if (acc != 0) {
            int e = lrsb40(acc) - 8;
            t = -e;
            acc = e >= 0 ? w40((uint64_t)acc << e) : asr64(acc, -e);
        }
        t -= g;
        if (t > 31) t = 31;
        if (t < -32) t = -32;
        y = 2 * inv * hi17(acc);
        y = t < 0 ? asr64(y, -t) : w40((uint64_t)y << t);
        x[j] = (int16_t)(uint16_t)((((uint64_t)y + 0x8000u) >> 16) & 0xFFFFu);
    }
}
