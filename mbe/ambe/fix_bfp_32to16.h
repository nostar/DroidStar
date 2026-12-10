/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_BFP_32TO16_H
#define CLEAN_FIX_BFP_32TO16_H

#include <stdint.h>

int16_t fix_bfp_32to16(int16_t *y, const int32_t *x, int n, int16_t *expw);

#endif
