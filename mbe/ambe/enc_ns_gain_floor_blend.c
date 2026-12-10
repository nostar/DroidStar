/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_ns_gain_floor_blend.h"
#include "tab_ns_gain.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t shl1_m40off(int64_t v)
{
    int64_t x = (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return w40((int64_t)((uint64_t)x << 1));
}

static int16_t hi16(int64_t v)
{
    return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu);
}

void enc_ns_gain_floor_blend(int16_t g[NSF_BINS], int16_t level, int16_t a, uint32_t mask)
{
    int32_t b = 16384 - a;
    int i;
    for (i = 0; i < NSF_BINS; i++) {
        int16_t f = level, m = g[i];
        if (!((mask >> (2 * (i / 2))) & 1u))
            f = hi16(shl1_m40off(w40(2 * (int64_t)tab_ns_gain[i] * level)));
        if (m > 16384) m = 16384;
        else if (f > m) m = f;
        g[i] = hi16(shl1_m40off(w40(w40(2 * (int64_t)m * b) + 2 * (int64_t)f * a)));
    }
}
