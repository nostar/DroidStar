/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_log_avg_to_f0_l.h"
#include "pitch_log2_to_f0_l.h"

void pitch_log_avg_to_f0_l(int32_t flag_a, int32_t flag_b, int16_t x_a, int16_t x_b,
                           int16_t l_gain, int16_t *f0, int16_t *l)
{
    int16_t x;
    if (flag_a == 0)
        x = x_b;
    else if (flag_b == 0)
        x = x_a;
    else {
        int32_t sum = (int32_t)x_a + (int32_t)x_b;
        x = (int16_t)(sum >= 0 ? sum / 2 : -((-sum + 1) / 2));
    }
    pitch_log2_to_f0_l(x, l_gain, f0, l);
}
