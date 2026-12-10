/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_log2.h"

static const int16_t log2_poly[6] = {
    0x5A82, -23636 , 0x570D, -23636 , 0x414A, -16384
};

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

static int64_t sfts(int64_t v, int n)
{
    v = lo32s(v);
    if (n < 0) return v >= 0 ? v >> -n : -((-(v + 1)) >> -n) - 1;
    return w40((uint64_t)v << n);
}

static int exp40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sb = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sb; b--) n++;
    return n - 8;
}

int64_t fix_log2(int16_t m, int16_t e)
{
    int64_t v = (int64_t)m * 65536, p;
    int32_t ex;
    int16_t t;
    if (v == 0) ex = 0x8000;
    else {
        int k = exp40(v);
        v = w40((uint64_t)v << k);
        ex = -k;
    }
    ex = s16((uint32_t)(ex + e));
    v = w40((uint64_t)(v - (int64_t)log2_poly[0] * 65536));
    t = s16((uint32_t)(((uint64_t)v >> 16) & 0xFFFFu));
    p = rnd((int64_t)log2_poly[1] * hi17(v) * 2);
    p = w40((uint64_t)(p + (int64_t)log2_poly[2] * 65536));
    p = rnd((int64_t)t * hi17(p) * 2);
    p = w40((uint64_t)(p + (int64_t)log2_poly[3] * 65536));
    p = rnd((int64_t)t * hi17(p) * 2);
    p = sfts(p, -1);
    p = w40((uint64_t)(p + (int64_t)log2_poly[4] * 65536));
    p = rnd((int64_t)t * hi17(p) * 2);
    p = sfts(p, 2);
    p = w40((uint64_t)(p + (int64_t)log2_poly[5] * 65536));
    p = sfts(p, -15);
    return w40((uint64_t)(p + (int64_t)ex * 65536));
}
