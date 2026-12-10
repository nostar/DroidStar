/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_VEC_MULT_SHIFT_H
#define CLEAN_FIX_VEC_MULT_SHIFT_H

#include <stdint.h>

void fix_vec_mult_shift(int16_t *y, const int16_t *x, int n, int16_t g, int shift);

#endif
