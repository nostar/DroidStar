/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_soft_pack.h"

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

int64_t fec_soft_pack(const int16_t *soft, int n, int b)
{
    int64_t acc = 0;
    int i;
    for (i = 0; i < n; i++) {
        int64_t bit = (int64_t)(soft[i] >> (b - 1 > 15 ? 15 : b - 1));
        int64_t a32 = (int64_t)(int32_t)(uint32_t)((uint64_t)acc & 0xFFFFFFFFu);
        acc = w40((uint64_t)w40((uint64_t)a32 * 2u) | (uint64_t)w40((uint64_t)bit));
    }
    return acc;
}
