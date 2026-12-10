/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_dot_norm.h"

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

int32_t fix_dot_norm(const int16_t *x, const int16_t *y, int n, int16_t *exp_out)
{
    int k = n > 128 ? 8 : n > 64 ? 7 : n > 32 ? 6 : n > 16 ? 5 : n > 8 ? 4 : n > 4 ? 3 : n > 2 ? 2 : 1;
    uint32_t sum = 0;
    int32_t v;
    int i, t;
    for (i = 0; i < n; i++) {
        int32_t p = (int32_t)x[i] * y[i];
        int32_t q = p >= 0 ? p >> (k - 1) : -((-(p + 1)) >> (k - 1)) - 1;
        sum += (uint32_t)q;
    }
    v = sum >= 0x80000000u ? (int32_t)(sum - 0x80000000u) - 0x7FFFFFFF - 1 : (int32_t)sum;
    t = norm32(v);
    *exp_out = (int16_t)(k - t);
    return (int32_t)((uint32_t)v << t);
}
