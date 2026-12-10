/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_pitch_encode.h"
#include "quant_pitch_log.h"
#include "pitch_index_to_f0_l.h"

static int16_t index_shift(int base, int16_t shift)
{
    int n = (int16_t)(uint16_t)((uint16_t)shift - 6u);
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n >= 0) return (int16_t)(uint16_t)(((uint32_t)base << n) & 0xFFFFu);
    return (int16_t)(n <= -16 ? 0 : base >> -n);
}

int16_t quant_pitch_encode(int16_t frame_type, int16_t shift, int16_t l_gain,
                           int16_t *f0, int16_t *l, int16_t *x)
{
    int dstar = l_gain == QPE_L_GAIN_DSTAR;
    int16_t idx;

    if (frame_type == QPE_FRAME_VOICE) {
        idx = quant_pitch_log(*f0, shift);
        *x = pitch_index_to_f0_l(idx, shift, l_gain, f0, l);
        return idx;
    }
    if (frame_type == QPE_FRAME_SILENCE) {
        *f0 = 16384;
        *x = dstar ? 20480 : 24596;
        *l = dstar ? 15 : 14;
    } else {
        *x = 0;
    }
    return index_shift(dstar ? 60 : 62, shift);
}
