/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_PICK_DETECTED_H
#define CLEAN_ENC_TONE_PICK_DETECTED_H

#include <stdint.h>

enum { TONE_REC_ID = 5, TONE_REC_LEVEL = 7, TONE_REC_SLOTS = 2, TONE_REC_WORDS = 11, TONE_NONE = 255 };

int16_t enc_tone_pick_detected(const int16_t rec[TONE_REC_WORDS], int16_t *tone, int16_t *level);

#endif
