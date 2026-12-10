/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_vec_max_idx16.h"

int16_t fix_vec_max_idx16(const int16_t *x, int n, int16_t *max)
{
    int16_t m = x[0];
    int i, k = 0;
    for (i = 1; i < n; i++)
        if (x[i] > m) { m = x[i]; k = i; }
    *max = m;
    return (int16_t)k;
}
