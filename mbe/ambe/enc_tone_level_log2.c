/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_level_log2.h"
#include "fix_log2_q.h"

enum { TONE_LEVEL_MAX = 30720, TONE_EXP_MIN = -59, TONE_EXP_BIAS = 30 };

int16_t enc_tone_level_log2(int16_t m, int16_t e, int16_t offset)
{
    int16_t v;
    if (e < TONE_EXP_MIN || m == 0) return 0;
    v = fix_log2_q(m, (int16_t)(uint16_t)((int32_t)e + TONE_EXP_BIAS), 5);
    v = (int16_t)(uint16_t)((int32_t)v + offset);
    if (v > TONE_LEVEL_MAX) return TONE_LEVEL_MAX;
    return v < 0 ? 0 : v;
}
