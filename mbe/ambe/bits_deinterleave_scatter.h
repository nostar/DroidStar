/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_BITS_DEINTERLEAVE_SCATTER_H
#define CLEAN_BITS_DEINTERLEAVE_SCATTER_H

#include <stdint.h>

void bits_deinterleave_scatter(uint16_t *dst, const uint16_t *src, int n, int step);

#endif
