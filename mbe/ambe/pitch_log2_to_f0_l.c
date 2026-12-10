/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_log2_to_f0_l.h"
#include "fix_div_s_l.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t s32(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (u & 0x80000000u) ? (int64_t)u - 0x100000000ll : (int64_t)u;
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)w40(v) >> 16) & 0xFFFFu); }

static int64_t sfts(int64_t v, int n)
{
    int64_t x = s32(v);
    if (n < 0) return x >> -n;
    return w40((int64_t)((uint64_t)x << n));
}

void pitch_log2_to_f0_l(int16_t x, int16_t l_gain, int16_t *f0, int16_t *l)
{
    int32_t u = (int32_t)((((uint32_t)(uint16_t)x << 5) & 0xFFFFu) >> 1);
    int32_t f = u - 16384;
    int32_t p2 = hi16((int64_t)f * f);
    int32_t p3 = hi16((int64_t)f * p2);
    int32_t p4 = hi16((int64_t)f * p3);
    int32_t p5 = hi16((int64_t)f * p4);
    int64_t a = w40((int64_t)23170 * 65536 + (int64_t)22265 * p2 + (int64_t)32121 * f
                    + (int64_t)10288 * p3 + (int64_t)3566 * p4 + (int64_t)989 * p5);
    int n = (int16_t)(uint16_t)((uint32_t)((x >> 11) - 14) & 0xFFFFu);
    int16_t period = hi16(sfts(a, n));
    int16_t q = (int16_t)(uint16_t)((uint64_t)fix_div_s_l((int32_t)1024 * 65536, period) & 0xFFFFu);
    int16_t m;
    *f0 = q > 27594 ? 27594 : (q < 4250 ? 4250 : q);
    m = hi16(sfts(2 * (int64_t)l_gain * period, -8));
    *l = m > 56 ? 56 : (m < 9 ? 9 : m);
}
