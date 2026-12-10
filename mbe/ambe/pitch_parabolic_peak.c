/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_parabolic_peak.h"
#include "fix_div_s_sat.h"

int16_t pitch_parabolic_peak_centre(int16_t k, int16_t n)
{
    if (k == 0) return 1;
    if ((int16_t)(uint16_t)((uint16_t)k - (uint16_t)n) == -1) return (int16_t)(uint16_t)((uint16_t)k - 1u);
    return k;
}

int32_t pitch_parabolic_peak(const int16_t *x, int16_t k, int16_t n)
{
    int16_t c = pitch_parabolic_peak_centre(k, n);
    int32_t ym = x[c - 1], y0 = x[c], yp = x[c + 1];
    int64_t curv = ((int64_t)yp + ym) * 32768 - (int64_t)y0 * 65536;
    int16_t hi = (int16_t)(uint16_t)(((uint64_t)curv >> 16) & 0xFFFFu);
    int16_t frac;
    if (hi >= 0) return (int32_t)((uint32_t)(uint16_t)k << 16);
    frac = (int16_t)(uint16_t)((uint64_t)fix_div_s_sat((ym - yp) * 16384, hi) & 0xFFFFu);
    return (int32_t)(((uint32_t)(uint16_t)c << 16) + (uint32_t)(2 * (int32_t)frac));
}
