/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_ALIGN_EXP32_H
#define CLEAN_FIX_ALIGN_EXP32_H

#include <stdint.h>

int16_t fix_align_exp32(int32_t *out, const int32_t *x, const int16_t *ex, int n);

#endif
