/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_PITCH_FRAME_TYPE_H
#define CLEAN_DEC_PITCH_FRAME_TYPE_H

#include <stdint.h>

enum { PFT_INVALID = 0, PFT_VOICE = 1, PFT_SILENCE = 2, PFT_TONE = 3 };

int16_t dec_pitch_frame_type(int16_t b0, int16_t scale, int16_t l_gain,
                             int16_t *type, int16_t *f0, int16_t *l);

#endif
