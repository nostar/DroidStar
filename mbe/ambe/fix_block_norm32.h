/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_BLOCK_NORM32_H
#define CLEAN_FIX_BLOCK_NORM32_H

#include <stdint.h>

int16_t fix_block_norm32(const int32_t *x, int n, int32_t *mant);

#endif
