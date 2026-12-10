/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_pair_select.h"
#include "fix_vec_sum32_scaled.h"
#include "tab_tone_pair_ranges.h"

static int32_t lo32(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (int32_t)(u >= 0x80000000u ? (int64_t)u - 0x100000000ll : (int64_t)u);
}

int16_t enc_tone_pair_select(const int32_t spec[ETPS_BINS])
{
    int32_t best = -1;
    int16_t idx = 0;
    int i;
    for (i = 0; i < 4; i++) {
        int a = tab_tone_pair_ranges[2 * i], span = tab_tone_pair_ranges[2 * i + 1] - a;
        int64_t score = fix_vec_sum32_scaled(spec + a, span + 5);
        int32_t sc;
        if (span >= 6)
            score -= fix_vec_sum32_scaled(spec + a + 5, span - 5);
        sc = lo32(score);
        if (sc >= best) {
            best = sc;
            idx = (int16_t)i;
        }
    }
    return idx;
}
