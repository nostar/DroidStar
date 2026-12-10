/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_BITS_INTERLEAVE_GATHER_H
#define CLEAN_BITS_INTERLEAVE_GATHER_H

#include <stdint.h>

void bits_interleave_gather(uint16_t *dst, const uint16_t *src, int n, int step);

#endif
