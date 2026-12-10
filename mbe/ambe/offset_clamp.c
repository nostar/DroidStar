/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "offset_clamp.h"

void offset_clamp(int16_t *x, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        int16_t v = (int16_t)(uint16_t)((uint16_t)x[i] + 170u);
        x[i] = v < 30719 ? v : 30719;
    }
}
