/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_HARMONIC_BAND_SUM_H
#define CLEAN_PITCH_HARMONIC_BAND_SUM_H

#include <stdint.h>

#define PHBS_MAX 16384

int pitch_harmonic_band_sum_reads(int16_t f, int16_t sh, int16_t n2, uint8_t used[PHBS_MAX]);

int pitch_harmonic_band_sum(const int16_t x[PHBS_MAX], int16_t f, int16_t sh, int16_t n2, int64_t *sum);

#endif
