/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_median3_smooth.h"

static int bit(uint16_t mask, int16_t n) { return n >= 0 && n <= 15 && ((mask >> n) & 1u); }

void vuv_median3_smooth(int32_t out[8], const int16_t cur[8], const int16_t lo_nb[8],
                        const int16_t hi_nb[8], uint16_t mask, int16_t d, int16_t k)
{
    const int16_t *a = bit(mask, (int16_t)(uint16_t)((uint16_t)k - (uint16_t)d + 2u)) ? lo_nb : cur;
    const int16_t *b = bit(mask, (int16_t)(uint16_t)((uint16_t)d + (uint16_t)k + 2u)) ? hi_nb : cur;
    int i;
    for (i = 0; i < 8; i++) {
        int16_t nb = a[i] > b[i] ? a[i] : b[i];
        int16_t v = cur[i] < nb ? cur[i] : nb;
        out[i] = (int32_t)((uint32_t)(uint16_t)v << 16);
    }
}
