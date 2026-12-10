/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_frame_power_spectrum.h"
#include "fix_block_normalize16.h"
#include "spec_window_rfft_power.h"
#include "clean.h"

int16_t spec_frame_power_spectrum(int16_t *frame, int32_t *power, const int16_t *x, int n, const int16_t *w,
                                  int off, int log2n, int nyq, int16_t scale)
{
    int16_t buf[SFPS_MAX_N], t = 0;

    util_copy16((uint16_t *)buf, (const uint16_t *)x, n);
    (void)fix_block_normalize16(buf, buf, n, &t);
    return spec_window_rfft_power(frame, buf, w, n, log2n, off, nyq,
                                  (int16_t)(uint16_t)((uint16_t)t + (uint16_t)scale), power);
}
