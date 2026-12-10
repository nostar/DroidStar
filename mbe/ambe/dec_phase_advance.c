/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_phase_advance.h"

static int32_t asr32(int32_t v, int n)
{
    int64_t w = v;
    return w >= 0 ? (int32_t)(w >> n) : (int32_t)(-((-(w + 1)) >> n) - 1);
}

static int16_t hi16(int32_t x) { return (int16_t)(uint16_t)((uint32_t)x >> 16); }

int32_t dec_phase_advance(int16_t cur, int16_t prev, int16_t voiced, int16_t on, int16_t n,
                          int32_t phase, int16_t *sel, int16_t *diff, int16_t *halved, int16_t *doubled)
{
    int32_t w, prod;
    *halved = 0;
    *diff = 0;
    *sel = cur;
    *doubled = 0;
    if (!voiced) {
        if (!on) return 0;
        *sel = prev;
        w = prev;
    } else if (!on) {
        w = cur;
    } else {
        int16_t q = prev;
        int do_b = cur >= hi16((int32_t)prev * 39320) || hi16((int32_t)prev * 26214) >= cur || cur >= 16384;
        if (!do_b) {
            *halved = 1;
            q = (int16_t)asr32(prev, 1);
        } else if (!(hi16((int32_t)cur * 27306) >= prev || prev >= hi16((int32_t)cur * 40960) || prev >= 16384)) {
            *doubled = 1;
            q = (int16_t)(uint16_t)((uint32_t)(uint16_t)prev << 1);
        }
        *diff = (int16_t)(uint16_t)((uint16_t)q - (uint16_t)cur);
        w = asr32((int32_t)cur + q, 1);
    }
    prod = (int32_t)(uint32_t)((uint32_t)(2 * (int64_t)n * w));
    return (int32_t)(uint32_t)((uint32_t)asr32(prod, 4) + (uint32_t)phase);
}
