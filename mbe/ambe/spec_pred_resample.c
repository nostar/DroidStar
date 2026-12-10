/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_pred_resample.h"
#include "fix_div_s_signed.h"

int32_t spec_pred_resample_step(int l, int lp)
{
    int16_t q = (int16_t)(uint16_t)((uint64_t)fix_div_s_signed(0x80000, (int16_t)l) & 0xFFFFu);
    int16_t b = (int16_t)(uint16_t)(((unsigned)lp << 9) & 0xFFFFu);
    int64_t p = 2 * (int64_t)q * b;
    int32_t lo = (int32_t)(uint32_t)((uint64_t)p & 0xFFFFFFFFu);
    return lo >= 0 ? lo >> 12 : -((-(lo + 1)) >> 12) - 1;
}

int spec_pred_resample_index(int32_t step, int i)
{
    uint32_t phase = (uint32_t)step * (uint32_t)(i + 1);
    int k = (int16_t)(uint16_t)(phase >> 16);
    return k < 55 ? k : 55;
}

int64_t spec_pred_resample(int16_t *y, const int16_t prev[SPEC_PRED_NPREV], int l, int lp)
{
    int64_t sum = 0;
    int32_t step;
    int i;
    if (l <= 0) return 0;
    step = spec_pred_resample_step(l, lp);
    for (i = 0; i < l; i++) {
        uint32_t phase = (uint32_t)step * (uint32_t)(i + 1);
        int k = spec_pred_resample_index(step, i);
        int64_t v;
        int32_t lo;
        if (k == 0)
            v = (int64_t)prev[0] * 65536;
        else {
            int32_t t = (int32_t)((phase & 0xFFFFu) >> 1);
            v = (int64_t)prev[k - 1] * 65536 + 2 * (int64_t)t * ((int32_t)prev[k] - prev[k - 1]);
        }
        y[i] = (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu);
        lo = (int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu);
        sum += lo >= 0 ? lo >> 6 : -((-(lo + 1)) >> 6) - 1;
    }
    return sum;
}
