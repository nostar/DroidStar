/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_abs_sum_decim8.h"
#include "fix_bfp_32to16.h"

enum { DECIM = 8, GROUPS = 32, SUM_SHIFT = 13 };

int16_t enc_abs_sum_decim8(int16_t env[32], const int16_t x[256], int16_t exp_in)
{
    int32_t v[GROUPS + 1];
    int64_t sum;
    int16_t ex = exp_in;
    int g, i;
    for (g = 0; g < GROUPS; g++) {
        sum = 0;
        for (i = 0; i < DECIM; i++) sum += x[DECIM * g + i] < 0 ? -(int32_t)x[DECIM * g + i] : x[DECIM * g + i];
        sum <<= SUM_SHIFT;
        v[g] = (int32_t)(sum > 0x7FFFFFFF ? 0x7FFFFFFF : sum);
    }
    v[GROUPS] = 0;
    (void)fix_bfp_32to16(env, v, GROUPS, &ex);
    return (int16_t)(uint16_t)((uint32_t)(uint16_t)ex - 3u);
}
