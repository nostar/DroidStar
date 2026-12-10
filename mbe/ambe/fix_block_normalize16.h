/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_BLOCK_NORMALIZE16_H
#define CLEAN_FIX_BLOCK_NORMALIZE16_H

#include <stdint.h>

int16_t fix_block_normalize16(int16_t *y, const int16_t *x, int n, int16_t *expw);

#endif
