/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_mpy_32_16_array.h"

int16_t fix_mpy_32_16_array(int32_t *out, const int32_t *x, int n,
                            int16_t mant, int16_t mexp, int16_t exp)
{
    int i;
    for (i = 0; i < n; i++) {
        int64_t p = (int64_t)x[i] * mant;
        int64_t q = p >= 0 ? p >> 15 : -((-(p + 1)) >> 15) - 1;
        out[i] = (int32_t)(uint32_t)((uint64_t)q & 0xFFFFFFFFu);
    }
    return (int16_t)(uint16_t)((uint16_t)exp + (uint16_t)mexp);
}
