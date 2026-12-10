/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_sqrt_norm.h"

static const int16_t sqrt_poly[4] = { -6538 , 0x714B, 0x283F, 0x5A82 };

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

int64_t fix_sqrt_norm(int32_t x, int16_t *e)
{
    int64_t m, y, r;
    int16_t ex, t1;
    int k;
    if (x == 0) return 0;
    k = exp40(x);
    m = w40((uint64_t)(int64_t)x << k);
    y = rnd((int64_t)sqrt_poly[0] * hi17(m) * 2);
    ex = s16((uint32_t)(-k + (int32_t)*e));
    y = w40((uint64_t)(y + (int64_t)sqrt_poly[1] * 65536));
    t1 = s16((uint32_t)(((uint64_t)y >> 16) & 0xFFFFu));
    r = rnd((int64_t)sqrt_poly[2] * 65536 + (int64_t)hi17(m) * t1 * 2);
    if ((uint16_t)ex & 1u) r = rnd((int64_t)sqrt_poly[3] * hi17(r) * 2);
    ex = s16((uint32_t)((int32_t)ex + 1));
    *e = (int16_t)(ex < 0 ? -((-(ex + 1)) >> 1) - 1 : ex >> 1);
    return r;
}
