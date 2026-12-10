/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dct_inverse.h"
#include "fix_copy_shl16.h"
#include "tab_cos_q15.h"
#include "tab_recip_q15.h"

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

void dct_inverse(int16_t *x, int n, int k)
{
    int16_t c[56];
    int K = k < n ? k : n, r, m;
    int64_t inv, d;
    if (n <= 0) return;
    c[0] = x[0];
    if (K >= 2) fix_copy_shl16(c + 1, x + 1, K - 1, 1);
    inv = tab_recip_q15[n];
    d = asr64(inv, 1);
    for (r = 0; r < n; r++) {
        int64_t ph = 64, acc = 0;
        for (m = 0; m < K; m++) {
            int idx = (int)(asr64(ph, 7) & 511);
            ph += d;
            acc += 2 * (int64_t)c[m] * tab_cos_q15[idx];
        }
        acc += 0x8000;
        if (acc > INT32_MAX) x[r] = 0x7FFF;
        else if (acc < INT32_MIN) x[r] = (int16_t)-0x8000;
        else x[r] = (int16_t)(uint16_t)(((uint64_t)acc >> 16) & 0xFFFFu);
        d += inv;
    }
}
