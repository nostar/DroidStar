/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_spec_skirt.h"

static int16_t next_floor(int16_t f, int16_t step)
{
    int32_t v = (int32_t)f - step;
    if (v > 32767) v = 32767;
    if (v < -32768) v = -32768;
    return (int16_t)(v < SKIRT_FLOOR_MIN ? SKIRT_FLOOR_MIN : v);
}

void enc_tone_spec_skirt(int16_t amp[SKIRT_WORDS], int16_t centre, int16_t top, int16_t step)
{
    int16_t f0 = top < SKIRT_FLOOR_MIN ? (int16_t)SKIRT_FLOOR_MIN : top, f;
    int i;
    f = f0;
    for (i = centre - 1; i >= 0; i--) {
        if (amp[i] < f) amp[i] = f;
        f = next_floor(f, step);
    }
    f = f0;
    for (i = centre + 1; i < SKIRT_WORDS; i++) {
        if (amp[i] < f) amp[i] = f;
        f = next_floor(f, step);
    }
}
