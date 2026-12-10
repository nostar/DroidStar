/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_align_exp32.h"
#include "clean.h"

static int32_t shift32(int32_t v, int sh)
{
    if (sh < -32) sh = -32;
    if (sh > 31) sh = 31;
    if (sh >= 0) return (int32_t)((uint32_t)v << sh);
    if (sh == -32) return v < 0 ? -1 : 0;
    return v >= 0 ? v >> -sh : -((-(v + 1)) >> -sh) - 1;
}

int16_t fix_align_exp32(int32_t *out, const int32_t *x, const int16_t *ex, int n)
{
    int16_t m = util_max16(ex, n);
    int i;
    for (i = 0; i < n; i++)
        out[i] = shift32(x[i], (int16_t)(uint16_t)((uint16_t)ex[i] - (uint16_t)m));
    return m;
}
