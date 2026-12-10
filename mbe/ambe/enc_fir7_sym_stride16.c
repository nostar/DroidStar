/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_fir7_sym_stride16.h"

static int64_t asr(int64_t v, int n)
{
    return v >= 0 ? v >> n : -((-v - 1) >> n) - 1;
}

void enc_fir7_sym_stride16(int16_t out[FIR7_CHANNELS], const int16_t *x, const int16_t h[FIR7_TAPS])
{
    int k, j;
    for (k = 0; k < FIR7_CHANNELS; k++) {
        int64_t acc = 8192;
        for (j = 0; j < FIR7_TAPS; j++)
            acc += asr(2 * (int64_t)x[k + FIR7_CHANNELS * j] * h[j], 3);
        acc *= 4;
        if (acc > INT32_MAX) acc = INT32_MAX;
        else if (acc < INT32_MIN) acc = INT32_MIN;
        out[k] = (int16_t)(uint16_t)((uint32_t)(int32_t)acc >> 16);
    }
}
