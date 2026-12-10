/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_masked_max_norm.h"

int32_t fix_masked_max_norm(const int16_t *x, const int16_t *mask, int n, int16_t *nexp)
{
    int32_t m = 0;
    int i, k = 0;
    for (i = 0; i < n; i++)
        if (mask[i] == 0 && (int32_t)x[i] * 65536 > m) m = (int32_t)x[i] * 65536;
    if (m == 0) { *nexp = (int16_t)-32768; return 0; }
    while (k < 31 && !((uint32_t)m & (0x40000000u >> k))) k++;
    *nexp = (int16_t)-k;
    return (int32_t)((uint32_t)m << k);
}
