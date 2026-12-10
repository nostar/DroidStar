/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_block_norm32.h"

int16_t fix_block_norm32(const int32_t *x, int n, int32_t *mant)
{
    int32_t m = 0;
    int i, e = 0;
    for (i = 0; i < n; i++) {
        if (x[i] == INT32_MIN) continue;
        if ((x[i] < 0 ? -x[i] : x[i]) > m) m = x[i] < 0 ? -x[i] : x[i];
    }
    if (m == 0) { *mant = 0; return 0; }
    while (m < 0x40000000) { m <<= 1; e++; }
    *mant = m;
    return (int16_t)-e;
}
