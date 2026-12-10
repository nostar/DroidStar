/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_vuv_encode.h"
#include "quant_vuv_index_to_mask.h"

int quant_vuv_encode(uint32_t *mask, uint32_t *pattern, int16_t *index, int16_t frame_type,
                     int16_t mode, int16_t size_mode, uint32_t prev,
                     const int16_t x[QVS_BANDS], const int16_t y[QVS_BANDS], const int16_t w[QVS_BANDS])
{
    int16_t best;
    uint32_t m, p;
    if (frame_type != 1) {
        int n = (int16_t)(uint16_t)((uint16_t)mode - 7u);
        uint32_t v;
        if (n > 31) n = 31;
        if (n < -32) n = -32;
        v = n >= 0 ? (n >= 16 ? 0u : (uint32_t)64 << n) : (uint32_t)(64 >> (n < -7 ? 7 : -n));
        *mask = 0;
        *pattern = 0;
        *index = (int16_t)(uint16_t)(v & 0xFFFFu);
        return 0;
    }
    if (quant_vuv_search(&best, x, y, w, mode, size_mode, prev))
        return 1;
    if (quant_vuv_index_to_mask(&m, &p, 1, mode, size_mode, best, prev))
        return 1;
    *mask = m;
    *pattern = p;
    *index = best;
    return 0;
}
