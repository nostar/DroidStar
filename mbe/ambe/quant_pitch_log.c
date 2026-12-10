/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_pitch_log.h"
#include "fix_log2.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u | ~0xFFFFFFFFFFull) : (int64_t)u;
}

static int64_t s32(int64_t v) { return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu); }

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

static int64_t sfts(int64_t v, int n)
{
    v = s32(v);
    return n < 0 ? v >> -n : w40((int64_t)((uint64_t)v << n));
}

int16_t quant_pitch_log(int16_t f0, int16_t shift)
{
    int16_t f = f0 < 4250 ? 4250 : f0, l, d;
    int n = (int16_t)(uint16_t)((uint32_t)(shift - 6) & 0xFFFFu);
    int64_t p;
    l = hi16(sfts(fix_log2(f, -4), 10));
    d = hi16(w40(-4350LL * 65536 - (int64_t)l * 65536));
    p = (int64_t)d * 47046;
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    return hi16(sfts(sfts(p, -5), n));
}
