/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_BLOCK_EXP16_H
#define CLEAN_FIX_BLOCK_EXP16_H

#include <stdint.h>

int16_t fix_block_exp16(const int16_t *x, int n, int16_t *maxabs);

#endif
