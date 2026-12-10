/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_sub_mean_scale.h"
#include "fix_div_s_signed.h"

static int64_t sat32(int64_t v)
{
    return v > INT32_MAX ? INT32_MAX : v < INT32_MIN ? INT32_MIN : v;
}

void fix_sub_mean_scale(int16_t *x, int n, int32_t sum, int16_t g)
{
    int16_t den = (int16_t)(uint16_t)(((unsigned)n << 9) & 0xFFFFu);
    int16_t q = (int16_t)(uint16_t)((uint64_t)fix_div_s_signed(sum, den) & 0xFFFFu);
    int64_t c = -((int64_t)q * g);
    int i;
    for (i = 0; i < n; i++) {
        int64_t p = 2 * (int64_t)x[i] * g, a;
        if (p > INT32_MAX) p = INT32_MAX;
        a = sat32((p >= 0 ? p >> 1 : -((-(p + 1)) >> 1) - 1) + c);
        a = sat32(2 * a);
        x[i] = (int16_t)(uint16_t)(((uint64_t)a >> 16) & 0xFFFFu);
    }
}
