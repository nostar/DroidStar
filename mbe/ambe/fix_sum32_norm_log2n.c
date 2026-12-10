/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_sum32_norm_log2n.h"

static int32_t asr32(int32_t v, int n)
{
    return v >= 0 ? v >> n : -((-(v + 1)) >> n) - 1;
}

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

int32_t fix_sum32_norm_log2n(const int32_t *x, int n, int16_t *exp_io)
{
    int k = 0, i, t;
    uint32_t sum = 0;
    int32_t v;
    if (n > 128) k = 8;
    else if (n > 64) k = 7;
    else if (n > 32) k = 6;
    else if (n > 16) k = 5;
    else if (n > 8) k = 4;
    else if (n > 4) k = 3;
    else if (n > 2) k = 2;
    else if (n >= 2) k = 1;
    for (i = 0; i < n; i++) sum += (uint32_t)asr32(x[i], k);
    v = (int32_t)(sum >= 0x80000000u ? (int64_t)sum - 0x100000000ll : (int64_t)sum);
    t = norm32(v);
    *exp_io = (int16_t)(uint16_t)((uint16_t)*exp_io + (uint16_t)k - (uint16_t)t);
    return (int32_t)(uint32_t)((uint32_t)v << t);
}
