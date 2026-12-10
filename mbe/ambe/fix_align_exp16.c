/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_align_exp16.h"
#include "clean.h"

static int16_t shift16(int16_t v, int sh)
{
    if (sh < -32) sh = -32;
    if (sh > 31) sh = 31;
    if (sh >= 0) return (int16_t)(uint16_t)(sh >= 16 ? 0u : ((uint32_t)(int32_t)v << sh) & 0xFFFFu);
    if (sh <= -16) return (int16_t)(v < 0 ? -1 : 0);
    return (int16_t)(v >= 0 ? v >> -sh : -((-(v + 1)) >> -sh) - 1);
}

int16_t fix_align_exp16(int16_t *out, const int16_t *x, const int16_t *ex, int n)
{
    int16_t m = util_max16(ex, n);
    int i;
    for (i = 0; i < n; i++)
        out[i] = shift16(x[i], (int16_t)(uint16_t)((uint16_t)ex[i] - (uint16_t)m));
    return m;
}
