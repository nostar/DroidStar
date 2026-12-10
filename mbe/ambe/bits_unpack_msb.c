/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "bits_unpack_msb.h"

void bits_unpack_msb(uint16_t *out, uint16_t v, int n)
{
    int j;
    for (j = 0; j < n; j++)
        out[n - 1 - j] = (uint16_t)(j < 16 ? (v >> j) & 1u : (v >> 15) & 1u);
}
