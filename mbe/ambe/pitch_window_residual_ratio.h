/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_WINDOW_RESIDUAL_RATIO_H
#define CLEAN_PITCH_WINDOW_RESIDUAL_RATIO_H

#include <stdint.h>

int16_t pitch_window_residual_ratio_start(int16_t pos, int16_t shift);
int16_t pitch_window_residual_ratio(const int16_t *x, int16_t a, int16_t a_exp, int16_t pos, int16_t shift);

#endif
