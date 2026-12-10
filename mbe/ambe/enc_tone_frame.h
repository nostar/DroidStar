/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_FRAME_H
#define CLEAN_ENC_TONE_FRAME_H

#include <stdint.h>
#include "dec_params_init.h"
#include "quant_params_init.h"

#define ETFR_FRAME_BITS 72
#define ETFR_VOICE_VUV  21845
#define ETFR_LEVEL_OFS  (-14336)
#define ETFR_SKIRT_STEP 512
#define ETFR_PITCH_SHIFT 7
#define ETFR_VUV_CODE   15

int enc_tone_frame(int16_t id, int16_t amp, uint16_t p[DP_WORDS], uint16_t q[QP_WORDS], uint16_t hdr[2],
                   uint16_t bits[ETFR_FRAME_BITS]);

#endif
