/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_pick_max4.h"
#include "fix_vec_sum32_scaled.h"

int16_t enc_tone_pick_max4(const int32_t *spec, const int16_t off[4], int32_t *max_out)
{
    int32_t best = 0, e;
    int16_t idx = 0;
    int i;
    for (i = 0; i < 4; i++) {
        e = (int32_t)(uint32_t)((uint64_t)fix_vec_sum32_scaled(spec + off[i], 7) & 0xFFFFFFFFu);
        if (e >= best) { best = e; idx = (int16_t)i; }
    }
    *max_out = best;
    return idx;
}
