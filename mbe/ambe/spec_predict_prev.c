/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_predict_prev.h"
#include "fix_sub_mean_scale.h"

void spec_predict_prev(int16_t *x, const int16_t prev[SPEC_PRED_NPREV], int l, int lp, int16_t rho)
{
    int64_t sum = spec_pred_resample(x, prev, l, lp);
    fix_sub_mean_scale(x, l, (int32_t)sum, rho);
}
