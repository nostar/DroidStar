/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "bits_deinterleave_scatter.h"

void bits_deinterleave_scatter(uint16_t *dst, const uint16_t *src, int n, int step)
{
    int i, j, k = 0;
    for (i = 0; i < step; i++)
        for (j = i; j < n; j += step) dst[j] = src[k++];
}
