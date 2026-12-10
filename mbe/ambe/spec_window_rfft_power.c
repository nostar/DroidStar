/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_window_rfft_power.h"
#include "util_window_sym.h"
#include "dct_rfft_forward.h"
#include "spec_cplx_power.h"

int16_t spec_window_rfft_power(int16_t *frame, const int16_t *x, const int16_t *w, int n, int log2n, int off,
                               int nyq, int16_t scale, int32_t *power)
{
    int size = 1 << log2n;
    util_window_sym(frame, x, w, n, size, off);
    scale = dct_rfft_forward(frame, log2n, nyq, scale);
    if (power) {
        spec_cplx_power(power, frame, (size >> 1) + nyq);
        scale = (int16_t)(uint16_t)((uint16_t)scale << 1);
    }
    return scale;
}
