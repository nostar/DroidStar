/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_sqrt_vec15.h"

static const int16_t sqrt_poly[4] = { -6538 , 0x714B, 0x283F, 0x5A82 };

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
}

static int32_t s16(uint32_t x)
{
    x &= 0xFFFFu;
    return x >= 0x8000u ? (int32_t)x - 0x10000 : (int32_t)x;
}

static int64_t lo32s(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (u & 0x80000000u) ? (int64_t)u - 0x100000000ll : (int64_t)u;
}

static int32_t hi17(int64_t v)
{
    uint32_t u = (uint32_t)(((uint64_t)v >> 16) & 0x1FFFFu);
    return (u & 0x10000u) ? (int32_t)u - 0x20000 : (int32_t)u;
}

static int64_t rnd(int64_t v)
{
    return w40((uint64_t)(v + 0x8000) & ~(uint64_t)0xFFFFu);
}

static int exp40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sb = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sb; b--) n++;
    return n - 8;
}

void fix_sqrt_vec15(const int32_t x[15], int16_t y[15], int16_t e, int16_t scale)
{
    int i;
    for (i = 0; i < 15; i++) {
        int64_t m, y1, r;
        int32_t ex, t3, n;
        int odd, k;
        if (x[i] == 0) { y[i] = 0; continue; }
        k = exp40(x[i]);
        m = w40((uint64_t)(int64_t)x[i] << k);
        y1 = rnd((int64_t)sqrt_poly[1] * 65536 + (int64_t)sqrt_poly[0] * hi17(m) * 2);
        ex = s16((uint32_t)(-k + (int32_t)e));
        odd = (int)((uint32_t)ex & 1u);
        ex = s16((uint32_t)(ex + 1));
        t3 = s16((uint32_t)(((uint64_t)y1 >> 16) & 0xFFFFu));
        r = rnd((int64_t)sqrt_poly[2] * 65536 + (int64_t)hi17(m) * t3 * 2);
        ex = ex < 0 ? -((-(ex + 1)) >> 1) - 1 : ex >> 1;
        if (odd) r = rnd((int64_t)sqrt_poly[3] * hi17(r) * 2);
        n = s16((uint32_t)(ex - (int32_t)scale));
        if (n > 31) n = 31;
        if (n < -32) n = -32;
        r = lo32s(r);
        if (n < 0) r = r >= 0 ? r >> -n : -((-(r + 1)) >> -n) - 1;
        else r = w40((uint64_t)r << n);
        y[i] = (int16_t)s16((uint32_t)((((uint64_t)r + 0x8000u) >> 16) & 0xFFFFu));
    }
}
