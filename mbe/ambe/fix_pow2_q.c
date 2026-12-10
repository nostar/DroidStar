/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_pow2.h"
#include "fix_pow2_q.h"

static int64_t lo32s(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (u & 0x80000000u) ? (int64_t)u - 0x100000000ll : (int64_t)u;
}

static int count(int32_t n)
{
    n &= 0xFFFF;
    if (n >= 0x8000) n -= 0x10000;
    return n > 31 ? 31 : n < -32 ? -32 : (int)n;
}

static uint32_t sfts32(int64_t v, int n)
{
    v = lo32s(v);
    if (n < 0) v = v >= 0 ? v >> -n : -((-(v + 1)) >> -n) - 1;
    else return (uint32_t)(((uint64_t)v << n) & 0xFFFFFFFFu);
    return (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
}

int16_t fix_pow2_q(int16_t x, int16_t qx, int16_t q)
{
    uint32_t v = sfts32((int64_t)x * 65536, count((int32_t)qx - 15));
    int16_t e;
    int64_t p = fix_pow2((int32_t)lo32s(v), &e);
    uint32_t w = sfts32(p, count((int32_t)e - (int32_t)q));
    uint32_t h = (uint32_t)(((uint64_t)lo32s(w) + 0x8000u) >> 16) & 0xFFFFu;
    return (int16_t)(h >= 0x8000u ? (int32_t)h - 0x10000 : (int32_t)h);
}
