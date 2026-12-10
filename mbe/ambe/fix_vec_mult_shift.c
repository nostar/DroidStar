/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_vec_mult_shift.h"

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

void fix_vec_mult_shift(int16_t *y, const int16_t *x, int n, int16_t g, int shift)
{
    int i;
    for (i = 0; i < n; i++) {
        int64_t p = (int64_t)x[i] * g * 2;
        uint64_t r = shift < 0 ? (uint64_t)asr64(p, -shift) : (uint64_t)p << shift;
        y[i] = (int16_t)(uint16_t)((r >> 16) & 0xFFFFu);
    }
}
