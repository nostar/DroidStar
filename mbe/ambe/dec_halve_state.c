/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_halve_state.h"

static int32_t asr32(int32_t v, int n)
{
    int64_t w = v;
    return w >= 0 ? (int32_t)(w >> n) : (int32_t)(-((-(w + 1)) >> n) - 1);
}

void dec_halve_state(int32_t *hist, int32_t *acc, int16_t *w3, int16_t *w2, int32_t *out)
{
    int32_t a = *hist;
    int32_t d = (int32_t)(uint32_t)((uint32_t)*acc - (uint32_t)a);
    int32_t h = asr32(a, 1);
    *hist = h;
    *out = h;
    *acc = (int32_t)(uint32_t)((uint32_t)asr32(d, 1) + (uint32_t)h);
    *w3 = (int16_t)asr32(*w3, 1);
    *w2 = (int16_t)asr32(*w2, 1);
}
