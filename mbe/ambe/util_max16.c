/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "clean.h"

int16_t util_max16(const int16_t *x, int n)
{
    int16_t m = x[0];
    int i;
    for (i = 1; i < n; i++)
        if (x[i] > m) m = x[i];
    return m;
}
