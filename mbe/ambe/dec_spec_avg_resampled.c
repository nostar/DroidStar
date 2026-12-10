/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_spec_avg_resampled.h"

void dec_spec_avg_resampled(int16_t *y, const int16_t a[SPEC_PRED_NPREV], int la,
                            const int16_t b[SPEC_PRED_NPREV], int lb, int l)
{
    int16_t ra[SPEC_PRED_NPREV], rb[SPEC_PRED_NPREV];
    int i;
    if (l <= 0) return;
    (void)spec_pred_resample(ra, a, l, la);
    (void)spec_pred_resample(rb, b, l, lb);
    for (i = 0; i < l; i++) {
        int32_t s = (int32_t)ra[i] + rb[i];
        y[i] = (int16_t)(s >= 0 ? s >> 1 : -((-(s + 1)) >> 1) - 1);
    }
}
