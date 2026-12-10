/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_uniform_recon.h"

int16_t quant_uniform_recon(int16_t k, int16_t nlev, int16_t step, int16_t sh)
{
    int32_t v = 2 * (int32_t)k - nlev + 1;
    int32_t v17 = (int32_t)((uint32_t)v & 0x1FFFFu);
    int64_t p;
    int32_t p32;
    int n = (int16_t)(uint16_t)(14 - (int32_t)sh);
    uint32_t r;
    if (v17 & 0x10000) v17 -= 0x20000;
    p = 2 * (int64_t)step * v17;
    p32 = (int32_t)(uint32_t)((uint64_t)p & 0xFFFFFFFFu);
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n >= 0)
        r = (uint32_t)(((uint64_t)(uint32_t)p32 << n) & 0xFFFFFFFFu);
    else {
        int64_t w = p32;
        r = (uint32_t)(w >= 0 ? w >> -n : -((-(w + 1)) >> -n) - 1);
    }
    return (int16_t)(uint16_t)(r >> 16);
}
