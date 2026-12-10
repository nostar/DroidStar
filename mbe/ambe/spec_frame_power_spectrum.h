/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_FRAME_POWER_SPECTRUM_H
#define CLEAN_SPEC_FRAME_POWER_SPECTRUM_H

#include <stdint.h>

#define SFPS_MAX_N 256

int16_t spec_frame_power_spectrum(int16_t *frame, int32_t *power, const int16_t *x, int n, const int16_t *w,
                                  int off, int log2n, int nyq, int16_t scale);

#endif
