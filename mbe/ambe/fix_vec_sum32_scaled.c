/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_vec_sum32_scaled.h"

static int32_t asr32(int32_t v, int n)
{
    if (v >= 0) return v >> n;
    return -((-(v + 1)) >> n) - 1;
}

int64_t fix_vec_sum32_scaled(const int32_t *x, int n)
{
    int k, i;
    uint32_t sum = 0;
    int32_t v;
    if (n < 2) k = 0;
    else if (n <= 2) k = 1;
    else if (n <= 4) k = 2;
    else if (n <= 8) k = 3;
    else k = 4;
    for (i = 0; i < n; i++) sum += (uint32_t)asr32(x[i], k);
    v = (int32_t)(sum >= 0x80000000u ? (int64_t)sum - 0x100000000ll : (int64_t)sum);
    if (k == 4) return (int64_t)v * 2;
    return (int64_t)asr32(v, 3 - k);
}
