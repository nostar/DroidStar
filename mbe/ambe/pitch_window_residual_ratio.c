/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_window_residual_ratio.h"
#include "util_sum16.h"
#include "fix_div_norm.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t asr(int64_t v, int n)
{
    if (v >= 0) return (int64_t)((uint64_t)v >> n);
    return -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

static int64_t sfts(int64_t v, int16_t t)
{
    int n = t > 31 ? 31 : t < -32 ? -32 : t;
    v = (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return n < 0 ? asr(v, -n) : w40((int64_t)((uint64_t)v << n));
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

int16_t pitch_window_residual_ratio_start(int16_t pos, int16_t shift)
{
    return hi16(w40(65536 + sfts((int64_t)pos * 65536, (int16_t)(uint16_t)((uint16_t)shift - 16u))));
}

int16_t pitch_window_residual_ratio(const int16_t *x, int16_t a, int16_t a_exp, int16_t pos, int16_t shift)
{
    int16_t k = pitch_window_residual_ratio_start(pos, shift);
    int16_t n = (int16_t)(uint16_t)(32u - (uint16_t)k);
    int32_t e = util_sum16(n > 0 ? x + k : x, n);
    int64_t m = e;
    int k2 = 0;
    int16_t q, qe;
    if (e <= 0) return 32767;
    while (m < ((int64_t)1 << 30)) { m *= 2; k2++; }
    q = fix_div_norm((int32_t)a * 65536, hi16(m), a_exp, (int16_t)-k2, &qe);
    if (qe > 0) return 0;
    return hi16(w40((int64_t)32767 * 65536 - sfts((int64_t)q * 65536, qe)));
}
