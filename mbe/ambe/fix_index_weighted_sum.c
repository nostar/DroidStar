/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_index_weighted_sum.h"

int32_t fix_index_weighted_sum(const int16_t *x, int n)
{
    int32_t acc = 0;
    int i;
    for (i = 1; i < n; i++) acc += 2 * i * (int32_t)x[i];
    return acc;
}
