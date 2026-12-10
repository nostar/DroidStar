/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_WINDOW_RFFT_POWER_H
#define CLEAN_SPEC_WINDOW_RFFT_POWER_H

#include <stdint.h>

int16_t spec_window_rfft_power(int16_t *frame, const int16_t *x, const int16_t *w, int n, int log2n, int off,
                               int nyq, int16_t scale, int32_t *power);

#endif
