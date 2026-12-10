/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_ALIGN_EXP16_H
#define CLEAN_FIX_ALIGN_EXP16_H

#include <stdint.h>

int16_t fix_align_exp16(int16_t *out, const int16_t *x, const int16_t *ex, int n);

#endif
