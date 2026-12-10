/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_pitch_frame_type.h"
#include "pitch_index_to_f0_l.h"

static int16_t thresh(int v, int n)
{
    uint32_t a;
    if (n >= 0)
        a = (uint32_t)v << n;
    else
        a = n <= -31 ? 0u : (uint32_t)v >> -n;
    return (int16_t)(uint16_t)(a & 0xFFFFu);
}

int16_t dec_pitch_frame_type(int16_t b0, int16_t scale, int16_t l_gain,
                             int16_t *type, int16_t *f0, int16_t *l)
{
    int n = (int16_t)(uint16_t)((uint16_t)scale - 6u);
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (b0 < thresh(62, n)) {
        *type = PFT_VOICE;
        return pitch_index_to_f0_l(b0, scale, l_gain, f0, l);
    }
    if (b0 == thresh(62, n)) {
        *f0 = 16384;
        *type = PFT_SILENCE;
        *l = 14;
        return 24596;
    }
    *type = b0 == thresh(63, n) ? PFT_TONE : PFT_INVALID;
    *f0 = 0;
    *l = 0;
    return 0;
}
