/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_shape_check.h"
#include "fix_index_weighted_sum.h"

int16_t enc_tone_shape_check(const int16_t bins[7], int16_t bins_exp, int16_t scale,
                             int16_t pos, int16_t offset, int16_t tol, int16_t ref_exp)
{
    int32_t s, n, q, a, b;
    uint32_t v;
    if (scale <= 0) return 0;
    s = fix_index_weighted_sum(bins, 7);
    n = (int16_t)(uint16_t)((int32_t)bins_exp - ref_exp);
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n >= 0) v = (uint32_t)s << n;
    else if (n == -32) v = s < 0 ? 0xFFFFFFFFu : 0;
    else v = (uint32_t)(s >> -n);
    q = (2 * (int32_t)pos * scale) >> 9;
    v = v + (uint32_t)(2 * (int32_t)scale * offset) - (uint32_t)q;
    a = (int32_t)v;
    a = (int32_t)(a < 0 ? 0u - v : v);
    b = (((int32_t)tol * (int32_t)(q & 0xFFFF)) >> 15) + 2 * (int32_t)tol * (q >> 16);
    b >>= 5;
    return a < b ? 1 : 0;
}
