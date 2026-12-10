/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_TONE_PARAMS_INIT_H
#define CLEAN_DEC_TONE_PARAMS_INIT_H

#include <stdint.h>

enum dec_tone_state_word {
    DEC_TONE_ID    = 0x3BC,
    DEC_TONE_AMP   = 0x3BD,
    DEC_TONE_WORDS = 0x3BE
};

int16_t dec_tone_params_init(uint16_t st[DEC_TONE_WORDS], int16_t id, int16_t level);

#endif
