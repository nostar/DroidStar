/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_golay_encode.h"

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t sext32(int64_t v)
{
    return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu);
}

static int parity(uint64_t u)
{
    int p = 0;
    while (u) { p ^= (int)(u & 1u); u >>= 1; }
    return p;
}

int64_t fec_golay_encode(const int16_t *rows, int nrows, int16_t data, int maskbits)
{
    uint64_t mask = ((uint64_t)1 << maskbits) - 1u;
    int64_t acc = 0;
    int i;
    for (i = 0; i < nrows; i++) {
        uint64_t sel = (uint64_t)(int64_t)rows[i] & (uint64_t)(int64_t)data & mask;
        acc = w40(((uint64_t)sext32(acc) << 1) | (uint64_t)parity(sel));
    }
    return w40((uint64_t)acc | ((uint64_t)(int64_t)data << nrows));
}
