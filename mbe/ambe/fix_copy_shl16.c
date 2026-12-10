/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_copy_shl16.h"
#include "clean.h"

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

void fix_copy_shl16(int16_t *y, const int16_t *x, int n, int shift)
{
    int i;
    if (shift == 0) {
        util_copy16((uint16_t *)y, (const uint16_t *)x, n);
        return;
    }
    if (n < 1) n = 1;
    for (i = 0; i < n; i++) {
        int64_t v = (int64_t)x[i] * 65536;
        uint64_t r = shift < 0 ? (uint64_t)asr64(v, -shift) : (uint64_t)v << shift;
        y[i] = (int16_t)(uint16_t)((r >> 16) & 0xFFFFu);
    }
}
