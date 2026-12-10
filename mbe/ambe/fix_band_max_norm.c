/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_band_max_norm.h"

static int32_t mant32(int32_t m, int16_t *nexp)
{
    int k = 0;
    if (m == 0) { *nexp = (int16_t)-32768; return 0; }
    while (k < 31 && !((uint32_t)m & (0x40000000u >> k))) k++;
    *nexp = (int16_t)-k;
    return (int32_t)((uint32_t)m << k);
}

int32_t fix_band_max_norm(const int16_t *x, const int16_t *label, int start, int end,
                          int16_t band, int16_t *nexp)
{
    int32_t m = 0;
    int i;
    for (i = start; i < end; i++)
        if (label[i] == band && (int32_t)x[i] * 65536 > m) m = (int32_t)x[i] * 65536;
    return mant32(m, nexp);
}
