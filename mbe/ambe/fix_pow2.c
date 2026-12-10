/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_pow2.h"

static const int16_t pow2_poly[6] = { 0x5762, 0x4ECB, 0x71AC, 0x7AFF, 0x58B9, 0x4000 };

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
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

static int64_t sftr(int64_t v, int n)
{
    v = lo32s(v);
    return v >= 0 ? v >> n : -((-(v + 1)) >> n) - 1;
}

int64_t fix_pow2(int32_t x, int16_t *e_out)
{
    uint32_t ux = (uint32_t)x;
    int32_t f = (int32_t)((ux & 0xFFFFu) >> 1);
    uint32_t hi1 = ((ux >> 16) + 1u) & 0xFFFFu;
    int64_t p;
    p = rnd((int64_t)pow2_poly[0] * f * 2);
    p = sftr(p, 3);
    p = w40((uint64_t)(p + (int64_t)pow2_poly[1] * 65536));
    p = rnd((int64_t)f * hi17(p) * 2);
    p = sftr(p, 3);
    p = w40((uint64_t)(p + sftr((int64_t)pow2_poly[2] * 65536, 1)));
    p = rnd((int64_t)f * hi17(p) * 2);
    p = sftr(p, 2);
    p = w40((uint64_t)(p + sftr((int64_t)pow2_poly[3] * 65536, 1)));
    p = rnd((int64_t)f * hi17(p) * 2);
    p = sftr(p, 1);
    p = w40((uint64_t)(p + (int64_t)pow2_poly[4] * 65536));
    p = rnd((int64_t)f * hi17(p) * 2);
    p = sftr(p, 1);
    *e_out = (int16_t)(hi1 >= 0x8000u ? (int32_t)hi1 - 0x10000 : (int32_t)hi1);
    return w40((uint64_t)(p + (int64_t)pow2_poly[5] * 65536));
}
