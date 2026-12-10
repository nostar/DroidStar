/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_LEVEL_TRACKER_H
#define CLEAN_ENC_LEVEL_TRACKER_H

#include <stdint.h>

enum {
    TRK_M = 0,
    TRK_E = 1,
    TRK_SMOOTH = 2,
    TRK_SLOW = 3,
    TRK_GAIN = 4,
    TRK_HOLD = 5,
    TRK_COUNT = 6,
    TRK_WORDS = 7
};

void enc_level_tracker(int16_t r[TRK_WORDS], int16_t x, int16_t prev, int16_t a, int16_t b);

#endif
