/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_detect_update.h"

void enc_tone_detect_update(int16_t rec[ETD_STATE], int half, uint16_t cmode,
                            const int32_t spec[ETD_BINS], int16_t spec_exp)
{
    int16_t *id = &rec[TONE_REC_ID + half], *pair = &rec[TONE_REC_LEVEL + 2 * half], level[2], t;

    if (!(cmode & TONE_CMODE_DETECT)) {
        *id = TONE_NONE;
        pair[1] = 0;
        pair[0] = 0;
        return;
    }
    level[0] = pair[0];
    level[1] = pair[1];
    t = enc_tone_detect(spec, spec_exp, 0, rec, level);
    if (t != ETD_NONE) {
        *id = t;
        pair[0] = level[0];
        pair[1] = level[1];
        rec[TONE_REC_HOLD] = 0;
    } else if (rec[TONE_REC_PREV] >= 128 && rec[TONE_REC_HOLD] > 0) {
        *id = rec[TONE_REC_PREV];
        rec[TONE_REC_HOLD] = (int16_t)(rec[TONE_REC_HOLD] - 1);
        pair[1] = TONE_HOLD_LEVEL;
        pair[0] = TONE_HOLD_LEVEL;
    } else {
        *id = TONE_NONE;
        pair[0] = 0;
        pair[1] = 0;
    }
    rec[TONE_REC_PREV] = *id;
}
