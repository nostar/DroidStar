/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_DETECT_UPDATE_H
#define CLEAN_ENC_TONE_DETECT_UPDATE_H

#include <stdint.h>
#include "enc_tone_detect.h"
#include "enc_tone_pick_detected.h"

enum { TONE_REC_HOLD = 3, TONE_REC_PREV = 4 };
#define TONE_CMODE_DETECT 0x1000
#define TONE_HOLD_LEVEL   (-20479)

void enc_tone_detect_update(int16_t rec[ETD_STATE], int half, uint16_t cmode,
                            const int32_t spec[ETD_BINS], int16_t spec_exp);

#endif
