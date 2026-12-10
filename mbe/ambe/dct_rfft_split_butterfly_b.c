/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dct_rfft_split_butterfly_b.h"

static int16_t half(int32_t v)
{
    return (int16_t)(v >= 0 ? v >> 1 : -((-(v + 1)) >> 1) - 1);
}

void dct_rfft_split_butterfly_b(int16_t *a, int16_t *b, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        int16_t *A = a + 2 * i, *B = b + 2 * (n - 1 - i);
        int32_t ar = A[0], ai = A[1], br = B[0], bi = B[1];
        A[0] = half(ar + br);
        A[1] = half(ai - bi);
        B[0] = half(bi + ai);
        B[1] = half(br - ar);
    }
}
