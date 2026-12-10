/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_peak_to_rest_ratio.h"
#include "fix_div_norm.h"

static int64_t mant(int64_t v, int16_t *nexp)
{
    int k = 0;
    if (v == 0) { *nexp = (int16_t)-32768; return 0; }
    while (v >= ((int64_t)1 << 31) || v < -((int64_t)1 << 31)) {
        v = v >= 0 ? v / 2 : -((-(v + 1)) / 2) - 1;
        k--;
    }
    while (v >= -((int64_t)1 << 30) && v < ((int64_t)1 << 30)) { v *= 2; k++; }
    *nexp = (int16_t)-k;
    return v;
}

int16_t pitch_peak_to_rest_ratio(int32_t peak, int32_t total, int16_t *exp)
{
    int64_t rest = (int64_t)total - peak, mp, mr;
    int16_t q, ep, er, e;
    if ((int32_t)(uint32_t)((uint64_t)rest & 0xFFFFFFFFu) <= 0) {
        *exp = 7;
        return peak < 0 ? 0 : 25600;
    }
    mp = mant(peak, &ep);
    mr = mant(rest, &er);
    q = fix_div_norm((int32_t)mp, (int16_t)(uint16_t)(((uint64_t)mr >> 16) & 0xFFFFu), ep, er, &e);
    if (e >= 8) { q = 25600; e = 7; }
    else if (e == 7 && q > 25600) q = 25600;
    *exp = e;
    return mp < 0 ? 0 : q;
}
