/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_round_shl_array.h"

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

void fix_round_shl_array(int16_t *y, const int32_t *x, int n, int shift)
{
    int i;
    for (i = 0; i < n; i++) {
        int64_t v = x[i];
        if (shift < 0) v = asr64(v, -shift);
        else {
            v *= (int64_t)1 << shift;
            if (v > 0x7FFFFFFFll) v = 0x7FFFFFFFll;
            else if (v < -0x80000000ll) v = -0x80000000ll;
        }
        v += 0x8000;
        y[i] = v > 0x7FFFFFFFll ? (int16_t)0x7FFF : (int16_t)asr64(v, 16);
    }
}
