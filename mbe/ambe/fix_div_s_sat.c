/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_div_s_sat.h"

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

static int64_t subc(int64_t acc, int32_t w)
{
    uint64_t du = (uint64_t)(acc - (int64_t)w * 32768) & 0xFFFFFFFFFFull;
    return (du & 0x8000000000ull) ? w40((uint64_t)acc << 1) : w40((du << 1) + 1u);
}

int64_t fix_div_s_sat(int32_t num, int16_t den)
{
    int neg = (num < 0) != (den < 0);
    int64_t a = num < 0 ? -(int64_t)num : (int64_t)num;
    int32_t d = den < 0 ? -(int32_t)den : (int32_t)den;
    int32_t w = d == 32768 ? -32768 : d;
    int64_t acc;
    int i;
    if (lo32s(a) < d) return 0;
    if ((a >> 16) >= w) return neg ? -32767 : 32767;
    acc = a >> 1;
    for (i = 0; i < 16; i++) acc = subc(acc, w);
    return neg ? w40((uint64_t)0 - (uint64_t)acc) : acc;
}
