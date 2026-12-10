/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_ceil_hi.h"

int32_t fix_ceil_hi(int32_t x, int16_t q)
{
    int32_t n = ((int32_t)q - 15) & 0xFFFF;
    int64_t v = x;
    if (n >= 0x8000) n -= 0x10000;
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n < 0) v = v >= 0 ? v >> -n : -((-(v + 1)) >> -n) - 1;
    else v = v * ((int64_t)1 << n);
    if (v > INT32_MAX) v = INT32_MAX;
    if (v < INT32_MIN) v = INT32_MIN;
    v += 0xFFFF;
    if (v > INT32_MAX) v = INT32_MAX;
    return (int32_t)((uint32_t)((uint64_t)v & 0xFFFF0000u));
}
