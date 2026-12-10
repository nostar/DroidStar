/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dct_fft_stage2_butterfly.h"

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

static int16_t hi_shift(int32_t v, int shift)
{
    int64_t a = (int64_t)v * 65536;
    uint64_t r = shift < 0 ? (uint64_t)asr64(a, -shift) : (uint64_t)a << shift;
    return (int16_t)(uint16_t)((r >> 16) & 0xFFFFu);
}

void dct_fft_stage2_butterfly(int16_t *x, int n, int shift)
{
    int i, k, pairs = n >> 1;
    for (i = 0; i < pairs; i++) {
        int16_t *p = x + 4 * i;
        for (k = 0; k < 2; k++) {
            int32_t a = p[k], b = p[k + 2];
            p[k] = hi_shift(a + b, shift);
            p[k + 2] = hi_shift(a - b, shift);
        }
    }
}
