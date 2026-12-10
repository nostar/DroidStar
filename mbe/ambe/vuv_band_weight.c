/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_band_weight.h"

static int bit(uint16_t mask, int16_t n) { return n >= 0 && n <= 15 && ((mask >> n) & 1u); }

int vuv_band_weight_uses_score(uint16_t mask, int16_t d, int16_t k)
{
    return bit(mask, (int16_t)(uint16_t)((uint16_t)d + (uint16_t)k + 2u))
        && bit(mask, (int16_t)(uint16_t)((uint16_t)k + 2u));
}

void vuv_band_weight(int32_t out[8], const int16_t x[8], const int16_t score[8],
                             uint16_t mask, int16_t d, int16_t k)
{
    int use = vuv_band_weight_uses_score(mask, d, k), i;
    for (i = 0; i < 8; i++) {
        if (use && score[i] < 4391) out[i] = (int32_t)x[i] * 43910;
        else if (use && score[i] < 6554) out[i] = 2 * (int32_t)x[i] * (5 * (int32_t)score[i]);
        else out[i] = (int32_t)((uint32_t)(uint16_t)x[i] << 16);
    }
}
