/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_block_exp16.h"

int16_t fix_block_exp16(const int16_t *x, int n, int16_t *maxabs)
{
    int16_t m = 0;
    int i, e = 0;
    for (i = 0; i < n; i++) {
        if (x[i] == INT16_MIN) continue;
        if ((x[i] < 0 ? -x[i] : x[i]) > m) m = (int16_t)(x[i] < 0 ? -x[i] : x[i]);
    }
    *maxabs = m;
    if (m == 0) return 0;
    while (((int32_t)m << e) < 0x4000) e++;
    return (int16_t)-e;
}
