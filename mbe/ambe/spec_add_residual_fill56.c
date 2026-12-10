/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_add_residual_fill56.h"

void spec_add_residual_fill56(int16_t x[SPEC_NAMP], const int16_t *r, int l)
{
    int i;
    for (i = 0; i < l; i++) {
        int32_t v = (int32_t)x[i] + r[i];
        x[i] = (int16_t)(v > 30719 ? 30719 : v < -30720 ? -30720 : v);
    }
    for (i = l; i < SPEC_NAMP; i++) x[i] = x[l - 1];
}
