/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_dtx_level_change.h"
#include "fix_log2_q.h"

static int16_t wrap16(int32_t x)
{
    return (int16_t)(uint16_t)(uint32_t)x;
}

static int16_t sat16(int32_t x)
{
    return (int16_t)(x > 32767 ? 32767 : x < -32768 ? -32768 : x);
}

int16_t enc_dtx_level_change(int16_t level[16], int32_t *level_sum,
                             const int16_t band_m[16], const int16_t band_e[16])
{
    uint32_t sum = 0, t32, k;
    int i;
    for (i = 0; i < DTX_BANDS; i++) {
        int32_t n = wrap16((int32_t)band_e[i] - 5);
        int16_t t, x, g;
        t32 = (uint32_t)(uint16_t)band_m[i] << 16;
        if (n > 31) n = 31;
        if (n < -32) n = -32;
        if (n >= 0) t32 <<= n;
        else if (n == -32) t32 = (int32_t)t32 < 0 ? 0xFFFFFFFFu : 0;
        else t32 = (uint32_t)((int32_t)t32 >> -n);
        t = wrap16(30720 + (int32_t)(t32 >> 16));
        x = wrap16((int32_t)t + 1024 + 64 * i);
        g = wrap16((int32_t)fix_log2_q(x > 102 ? x : 102, 5, 5) - 541);
        if (g < 0) t = sat16((int32_t)t + g);
        level[i] = t;
        sum += (uint32_t)(int32_t)t;
    }
    k = (int32_t)sum > 0x10000 ? 8192u : 16384u;
    if ((int32_t)(((sum - (uint32_t)*level_sum) << 6) + 30u * k) < 0) {
        *level_sum = (int32_t)sum;
        return 2;
    }
    return 0;
}
