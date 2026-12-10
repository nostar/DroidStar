/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_sum32_norm.h"

static int32_t s32(uint32_t u)
{
    return u >= 0x80000000u ? (int32_t)(u - 0x80000000u) - 0x7FFFFFFF - 1 : (int32_t)u;
}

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

int16_t fix_sum32_norm(const int32_t *x, int n, int16_t *exp_io)
{
    uint32_t sum = 0;
    int32_t v, bound, lo;
    uint32_t hi;
    int i, t, e;
    for (i = 0; i < n; i++) sum += (uint32_t)asr32(x[i], 7);
    lo = (int32_t)((uint32_t)(n * 127) & 0xFFFFu);
    if (lo >= 0x8000) lo -= 0x10000;
    bound = asr32(s32(0x7FFFFFFFu - (uint32_t)lo), 7);
    v = s32(sum);
    e = *exp_io;
    if (v >= bound) e += 7;
    else {
        sum = 0;
        for (i = 0; i < n; i++) sum += (uint32_t)x[i];
        v = s32(sum);
    }
    t = norm32(v);
    e = (e - t) & 0xFFFF;
    *exp_io = (int16_t)(e >= 0x8000 ? e - 0x10000 : e);
    hi = (((uint32_t)v << t) >> 16) & 0xFFFFu;
    return (int16_t)(hi >= 0x8000u ? (int32_t)hi - 0x10000 : (int32_t)hi);
}
