/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_float_lt.h"

static int32_t wrap16(int32_t x)
{
    x &= 0xFFFF;
    return x >= 0x8000 ? x - 0x10000 : x;
}

static int32_t asr32(int32_t v, int n)
{
    int64_t w = v;
    if (w >= 0) return (int32_t)(w >> n);
    return (int32_t)(-((-(w + 1)) >> n) - 1);
}

int16_t fix_float_lt(int16_t m1, int16_t e1, int16_t m2, int16_t e2)
{
    int32_t a = (int32_t)((uint32_t)(uint16_t)m1 << 16);
    int32_t b = (int32_t)((uint32_t)(uint16_t)m2 << 16);
    int32_t d = wrap16((int32_t)e2 - e1);
    if (d > 0) a = asr32(a, d > 32 ? 32 : d);
    else b = asr32(b, -d > 32 ? 32 : -d);
    return (int16_t)(a < b);
}
