/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_div_subc.h"

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
}

uint16_t fix_div_subc(int32_t num, int16_t den, int steps)
{
    int64_t acc = num, s = (int64_t)den * 32768;
    int i;
    for (i = 0; i < steps; i++) {
        uint64_t du = (uint64_t)(acc - s) & 0xFFFFFFFFFFull;
        acc = (du & 0x8000000000ull) ? w40((uint64_t)acc << 1) : w40((du << 1) + 1u);
    }
    return (uint16_t)((uint64_t)acc & 0xFFFFu);
}
