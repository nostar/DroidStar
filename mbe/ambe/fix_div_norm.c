/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_div_norm.h"

#define MAX32 ((int64_t)0x7FFFFFFFll)
#define MIN32 (-(int64_t)0x80000000ll)

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
}

static int16_t s16(uint32_t x)
{
    x &= 0xFFFFu;
    return (int16_t)(x >= 0x8000u ? (int32_t)x - 0x10000 : (int32_t)x);
}

static int exp40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sb = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sb; b--) n++;
    return n - 8;
}

int16_t fix_div_norm(int32_t num, int16_t den, int16_t e_num, int16_t e_den, int16_t *e_out)
{
    int neg = (num < 0) != (den < 0);
    int64_t a = num < 0 ? -(int64_t)num : (int64_t)num;
    int64_t d = den < 0 ? -(int64_t)den : (int64_t)den;
    int64_t dhi = d * 65536, acc, q;
    int16_t t0 = e_num, t1 = 0, mant;
    int i;
    if (a > MAX32) a = MAX32;
    if (dhi > MAX32) dhi = MAX32;
    if (!(a < dhi)) { a >>= 1; t0 = s16((uint32_t)(uint16_t)t0 + 1u); }
    acc = a >> 1;
    for (i = 0; i < 16; i++) {
        uint64_t du = (uint64_t)(acc - d * 32768) & 0xFFFFFFFFFFull;
        acc = (du & 0x8000000000ull) ? w40((uint64_t)acc << 1) : w40((du << 1) + 1u);
    }
    if (neg) {
        int64_t n = -acc;
        acc = n > MAX32 ? MAX32 : n < MIN32 ? MIN32 : n;
    }
    q = (int64_t)s16((uint32_t)((uint64_t)acc & 0xFFFFu)) * 65536;
    if (q != 0) {
        int k = exp40(q);
        q = w40((uint64_t)q << k);
        t1 = (int16_t)-k;
    }
    mant = s16((uint32_t)(((uint64_t)q >> 16) & 0xFFFFu));
    *e_out = mant == 0 ? 0 : s16((uint32_t)((int32_t)t0 - (int32_t)e_den + (int32_t)t1));
    return mant;
}
