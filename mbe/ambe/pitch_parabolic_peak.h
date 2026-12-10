/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_PARABOLIC_PEAK_H
#define CLEAN_PITCH_PARABOLIC_PEAK_H

#include <stdint.h>

int16_t pitch_parabolic_peak_centre(int16_t k, int16_t n);
int32_t pitch_parabolic_peak(const int16_t *x, int16_t k, int16_t n);

#endif
