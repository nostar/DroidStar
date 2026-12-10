/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_MPY_32_16_ARRAY_H
#define CLEAN_FIX_MPY_32_16_ARRAY_H

#include <stdint.h>

int16_t fix_mpy_32_16_array(int32_t *out, const int32_t *x, int n,
                            int16_t mant, int16_t mexp, int16_t exp);

#endif
