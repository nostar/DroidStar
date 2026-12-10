/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_mult_array.h"

void fix_mult_array(int16_t *y, const int16_t *x, int n, int16_t g)
{
    int i;
    if (n < 1) n = 1;
    for (i = 0; i < n; i++) {
        uint32_t p = (uint32_t)((int32_t)x[i] * g) << 1;
        y[i] = (int16_t)(uint16_t)(p >> 16);
    }
}
