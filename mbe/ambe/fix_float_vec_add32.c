/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_float_vec_add32.h"

static int32_t asr32(int32_t v, int n)
{
    int64_t w = v;
    if (w >= 0) return (int32_t)(w >> n);
    return (int32_t)(-((-(w + 1)) >> n) - 1);
}

int16_t fix_float_vec_add32(int32_t *out, const int32_t *x1, int16_t e1,
                            const int32_t *x2, int16_t e2, int n)
{
    int16_t E = e1 > e2 ? e1 : e2;
    int32_t s1 = (int32_t)E - e1, s2 = (int32_t)E - e2;
    int i;
    if (s1 > 32) s1 = 32;
    if (s2 > 32) s2 = 32;
    for (i = 0; i < n; i++) {
        int64_t v = (int64_t)asr32(x2[i], (int)s2) + asr32(x1[i], (int)s1);
        if (v > INT32_MAX) v = INT32_MAX;
        if (v < INT32_MIN) v = INT32_MIN;
        out[i] = (int32_t)v;
    }
    return E;
}
