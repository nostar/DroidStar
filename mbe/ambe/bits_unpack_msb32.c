/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "bits_unpack_msb32.h"

void bits_unpack_msb32(uint16_t *out, uint32_t x, int n)
{
    int j;
    for (j = 0; j < n; j++)
        out[n - 1 - j] = (uint16_t)(j < 32 ? (x >> j) & 1u : (x >> 31) & 1u);
}
