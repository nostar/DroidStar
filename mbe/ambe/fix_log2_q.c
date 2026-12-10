/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_log2.h"
#include "fix_log2_q.h"

#define MAX32 ((int64_t)0x7FFFFFFFll)
#define MIN32 (-(int64_t)0x80000000ll)

int16_t fix_log2_q(int16_t m, int16_t e, int16_t q)
{
    int64_t v = fix_log2(m, e);
    int32_t n = (int32_t)(uint16_t)(15 - q);
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    uint32_t h;
    if (n >= 0x8000) n -= 0x10000;
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    v = (u & 0x80000000u) ? (int64_t)u - 0x100000000ll : (int64_t)u;
    if (n < 0) v = v >= 0 ? v >> -n : -((-(v + 1)) >> -n) - 1;
    else if (v > (MAX32 >> n)) v = MAX32;
    else if (v < -((int64_t)1 << (31 - n))) v = MIN32;
    else v = v * ((int64_t)1 << n);
    v += 0x8000;
    if (v > MAX32) v = MAX32;
    if (v < MIN32) v = MIN32;
    h = (uint32_t)(((uint64_t)v >> 16) & 0xFFFFu);
    return (int16_t)(h >= 0x8000u ? (int32_t)h - 0x10000 : (int32_t)h);
}
