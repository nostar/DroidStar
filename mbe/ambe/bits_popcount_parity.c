/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "bits_popcount_parity.h"

int bits_popcount_parity(int64_t ac, int16_t n, int *parity)
{
    uint64_t m, u;
    int c = 0;
    if (n < 0) m = 0xFFFFFFFFFFull;
    else if (n > 31) m = 0x7FFFFFFFull;
    else m = ((uint64_t)1 << n) - 1u;
    u = (uint64_t)ac & 0xFFFFFFFFFFull & m;
    while (u) { c += (int)(u & 1u); u >>= 1; }
    *parity = c & 1;
    return c;
}
