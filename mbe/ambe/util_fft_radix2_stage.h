/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_UTIL_FFT_RADIX2_STAGE_H
#define CLEAN_UTIL_FFT_RADIX2_STAGE_H

#include <stdint.h>

void util_fft_radix2_stage(int16_t *a, int16_t *b, int n, int step, int shift);

#endif
