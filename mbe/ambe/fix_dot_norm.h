/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_DOT_NORM_H
#define CLEAN_FIX_DOT_NORM_H

#include <stdint.h>

int32_t fix_dot_norm(const int16_t *x, const int16_t *y, int n, int16_t *exp_out);

#endif
