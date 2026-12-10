/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dct_fft_stage1_butterfly.h"

void dct_fft_stage1_butterfly(int16_t *x, int n)
{
    int i, k, pairs = n >> 1;
    for (i = 0; i < pairs; i++) {
        int16_t *p = x + 4 * i;
        for (k = 0; k < 2; k++) {
            int32_t a = p[k], b = p[k + 2];
            p[k] = (int16_t)(uint16_t)((uint32_t)(a + b) & 0xFFFFu);
            p[k + 2] = (int16_t)(uint16_t)((uint32_t)(a - b) & 0xFFFFu);
        }
    }
}
