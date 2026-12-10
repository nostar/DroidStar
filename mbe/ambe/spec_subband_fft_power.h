/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_SUBBAND_FFT_POWER_H
#define CLEAN_SPEC_SUBBAND_FFT_POWER_H

#include <stdint.h>

#define SSFP_N      58
#define SSFP_FRAME  64
#define SSFP_BANDS   6
#define SSFP_POWER  32

int16_t spec_subband_fft_power(int16_t frame[SSFP_FRAME], const int16_t *hist, const int16_t *newx, int nnew,
                               const int16_t bounds[SSFP_BANDS + 1], const int16_t shifts[SSFP_BANDS + 1],
                               int16_t base, int32_t *power);

#endif
