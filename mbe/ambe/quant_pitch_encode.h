/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_PITCH_ENCODE_H
#define CLEAN_QUANT_PITCH_ENCODE_H

#include <stdint.h>

enum { QPE_FRAME_VOICE = 1, QPE_FRAME_SILENCE = 2, QPE_L_GAIN_DSTAR = 30324 };

int16_t quant_pitch_encode(int16_t frame_type, int16_t shift, int16_t l_gain,
                           int16_t *f0, int16_t *l, int16_t *x);

#endif
