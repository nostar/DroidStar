/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_voiced_level_smooth.h"
#include "bits_popcount_parity.h"

int16_t dec_voiced_level_smooth(uint32_t vuv_mask, int16_t level, int16_t x)
{
    int par;
    int64_t a;
    uint32_t u;
    if (bits_popcount_parity((int64_t)(vuv_mask & 0x55555555u), 32, &par) < 8)
        return level;
    a = (int64_t)x * 0xCCCC;
    a = (a >= 0) ? a / 16 : -((-a + 15) / 16);
    a += (int64_t)level * 0xF332;
    u = (uint32_t)((uint64_t)a & 0xFFFFFFFFu);
    return (int16_t)(uint16_t)(u >> 16);
}
