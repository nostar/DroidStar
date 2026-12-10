/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_float_sub.h"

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

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

int16_t fix_float_sub(int16_t m1, int16_t e1, int16_t m2, int16_t e2, int16_t *e_out)
{
    int32_t d = wrap16((int32_t)e1 - e2), E, a, b, v, hi;
    int n;
    if (m2 == 0 || d >= 32) {
        *e_out = m1 != 0 ? e1 : 0;
        return m1;
    }
    if (m1 == 0 || wrap16(-d) >= 32) {
        *e_out = e2;
        return (int16_t)wrap16(-(int32_t)m2);
    }
    E = (e1 < e2 ? e2 : e1) + 1;
    a = asr32((int32_t)((uint32_t)(uint16_t)m1 << 16), (int)(E - e1));
    b = asr32((int32_t)((uint32_t)(uint16_t)m2 << 16), (int)(E - e2));
    v = a - b;
    if (v == 0) { *e_out = 0; return 0; }
    n = norm32(v);
    hi = wrap16((int32_t)(((uint32_t)v << n) >> 16));
    *e_out = (int16_t)(hi != 0 ? wrap16(E - n) : 0);
    return (int16_t)hi;
}
