/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_FLOAT_VEC_ADD32_H
#define CLEAN_FIX_FLOAT_VEC_ADD32_H

#include <stdint.h>

int16_t fix_float_vec_add32(int32_t *out, const int32_t *x1, int16_t e1,
                            const int32_t *x2, int16_t e2, int n);

#endif
