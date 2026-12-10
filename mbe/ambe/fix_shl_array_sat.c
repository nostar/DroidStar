/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_shl_array_sat.h"

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

void fix_shl_array_sat(int16_t *y, const int16_t *x, int n, int shift)
{
    int i;
    for (i = 0; i < n; i++) {
        int64_t v = (int64_t)x[i] * 65536;
        if (shift < 0) v = asr64(v, -shift);
        else v *= (int64_t)1 << shift;
        if (v > 0x7FFFFFFFll) y[i] = 0x7FFF;
        else if (v < -0x80000000ll) y[i] = (int16_t)-0x8000;
        else y[i] = (int16_t)asr64(v, 16);
    }
}
