/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_TONE_FRAME_UNPACK_H
#define CLEAN_DEC_TONE_FRAME_UNPACK_H

#include <stdint.h>
#include "dec_params_init.h"

#define DTF_BITS 16
#define DTF_PREV_L 4

int16_t dec_tone_id_map(int16_t field);

int16_t dec_tone_frame_unpack(uint16_t p[DP_WORDS], uint16_t dst[DP_WORDS], int16_t *prev_l,
                              const uint16_t **cur);

#endif
