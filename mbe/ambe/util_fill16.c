/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_fill16.h"

void util_fill16(uint16_t *dst, uint16_t v, int n)
{
    int i;
    for (i = 0; i < n; i++) dst[i] = v;
}
