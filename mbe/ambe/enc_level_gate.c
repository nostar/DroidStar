/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_level_gate.h"
#include "fix_float_gt.h"

int16_t enc_level_gate(int16_t level, int16_t noise, int16_t metric_m, int16_t metric_e)
{
    if (noise > -7680) return 1;
    if (fix_float_gt(metric_m, metric_e, -20480, 5)) return 1;
    return (int32_t)level - noise < 3840 ? 1 : 0;
}
