/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "clean.h"

void util_copy16(uint16_t *dst, const uint16_t *src, int n)
{
    int i;
    for (i = 0; i < n; i++) dst[i] = src[i];
}
