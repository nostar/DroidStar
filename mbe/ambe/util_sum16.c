/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_sum16.h"

int32_t util_sum16(const int16_t *x, int n)
{
    int32_t s = 0;
    int i;
    for (i = 0; i < n; i++) s += x[i];
    return s;
}
