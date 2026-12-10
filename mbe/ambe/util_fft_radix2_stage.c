/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_fft_radix2_stage.h"
#include "tab_cos_q15.h"

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

static int16_t out(int64_t v, int shift)
{
    uint64_t r = shift < 0 ? (uint64_t)asr64(v, -shift) : (uint64_t)v << shift;
    return (int16_t)(uint16_t)((r >> 16) & 0xFFFFu);
}

void util_fft_radix2_stage(int16_t *a, int16_t *b, int n, int step, int shift)
{
    int j;
    for (j = 0; j < n; j++) {
        int16_t *A = a + 2 * j, *B = b + 2 * (n - 1 - j);
        int64_t c = tab_cos_q15[(j + 1) * step], sn = tab_cos_q15[128 + (j + 1) * step];
        int64_t ar = (int64_t)A[0] * 65536, ai = (int64_t)A[1] * 65536;
        int64_t p = 2 * B[0] * c - 2 * B[1] * sn;
        int64_t q = 2 * B[0] * sn + 2 * B[1] * c;
        A[0] = out(ar + p, shift);
        A[1] = out(ai + q, shift);
        B[0] = out(ar - p, shift);
        B[1] = out(q - ai, shift);
    }
}
