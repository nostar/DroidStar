/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_cplx_power.h"

void spec_cplx_power(int32_t *p, const int16_t *x, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        int64_t re = x[2 * i], im = x[2 * i + 1];
        p[i] = (int32_t)(uint32_t)((uint64_t)(2 * (re * re + im * im)) & 0xFFFFFFFFu);
    }
}
