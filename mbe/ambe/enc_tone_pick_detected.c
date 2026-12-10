/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_pick_detected.h"

int16_t enc_tone_pick_detected(const int16_t rec[TONE_REC_WORDS], int16_t *tone, int16_t *level)
{
    int j;
    *tone = TONE_NONE;
    for (j = 0; j < TONE_REC_SLOTS; j++) {
        if (rec[TONE_REC_ID + j] != TONE_NONE) {
            *tone = rec[TONE_REC_ID + j];
            *level = (int16_t)(((int32_t)rec[TONE_REC_LEVEL + 2 * j] + rec[TONE_REC_LEVEL + 2 * j + 1]) >> 1);
            return 1;
        }
    }
    return 0;
}
