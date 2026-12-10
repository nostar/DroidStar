/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_ramp_mac32.h"

#define MAX32 ((int64_t)0x7FFFFFFFll)
#define MIN32 (-(int64_t)0x80000000ll)

static int64_t sat32(int64_t v) { return v > MAX32 ? MAX32 : v < MIN32 ? MIN32 : v; }

static int64_t asr64(int64_t v, int n)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

void dec_ramp_mac32(int32_t *y, const int32_t *x, int n, int16_t step_hi, int16_t shift)
{
    int64_t r = 0, step, v = (int64_t)step_hi * 65536;
    int sh = shift > 31 ? 31 : shift < -32 ? -32 : shift, k;
    step = sh < 0 ? asr64(v, -sh) : w40((uint64_t)v << sh);
    for (k = 0; k < n; k++) {
        int64_t t = hi16(r), a, b;
        int64_t xh = (int16_t)(uint16_t)((uint32_t)x[k] >> 16);
        int64_t xl = (int64_t)((uint32_t)x[k] & 0xFFFFu);
        a = sat32((int64_t)x[k] - 2 * t * xh);
        b = asr64(t * xl, 15);
        a = sat32(a - b);
        y[k] = (int32_t)sat32(a + y[k]);
        r = sat32(r + step);
    }
}
