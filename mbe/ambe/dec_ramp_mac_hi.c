/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_ramp_mac_hi.h"

#define MAX32 ((int64_t)0x7FFFFFFFll)
#define MIN32 (-(int64_t)0x80000000ll)

static int64_t sat32(int64_t v) { return v > MAX32 ? MAX32 : v < MIN32 ? MIN32 : v; }

static int64_t asr64(int64_t v, int n)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

void dec_ramp_mac_hi(int32_t *y, const int32_t *x, int n, int16_t step_hi, int16_t shift)
{
    int64_t r = 0, step, v = (int64_t)step_hi * 65536;
    int sh = shift > 31 ? 31 : shift < -32 ? -32 : shift, k;
    if (sh < 0) step = asr64(v, -sh);
    else {
        int64_t p = v * ((int64_t)1 << sh);
        step = sat32(p);
    }
    for (k = 0; k < n; k++) {
        int64_t t = hi16(r), acc;
        int64_t xh = (int16_t)(uint16_t)((uint32_t)x[k] >> 16);
        int64_t xl = (int64_t)((uint32_t)x[k] & 0xFFFFu);
        acc = asr64(t * xl, 15);
        acc = sat32(acc + 2 * xh * t);
        y[k] = (int32_t)sat32(acc + y[k]);
        r = sat32(r + step);
    }
}
