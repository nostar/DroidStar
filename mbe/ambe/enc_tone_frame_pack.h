/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_FRAME_PACK_H
#define CLEAN_ENC_TONE_FRAME_PACK_H

#include <stdint.h>
#include "dec_params_init.h"

#define ETF_BITS      27
#define ETF_GAP_FIRST 7
#define ETF_GAP_N     4
#define ETF_ID_MAX    895

void enc_tone_frame_pack(uint16_t p[DP_WORDS], uint16_t **cur, int16_t id, int16_t amp);

#endif
