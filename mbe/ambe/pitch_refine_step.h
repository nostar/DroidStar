/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_REFINE_STEP_H
#define CLEAN_PITCH_REFINE_STEP_H

#include <stdint.h>

int16_t pitch_refine_step(int16_t out[4], int16_t k, int16_t f, int16_t fexp, int16_t lim);

#endif
