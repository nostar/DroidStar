/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_SUB_MEAN_SCALE_H
#define CLEAN_FIX_SUB_MEAN_SCALE_H

#include <stdint.h>

void fix_sub_mean_scale(int16_t *x, int n, int32_t sum, int16_t g);

#endif
