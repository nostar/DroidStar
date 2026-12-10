/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_peak_hold_diff.h"

enum { PHD_DECAY = 58018 };

void enc_peak_hold_diff(int16_t tab[PHD_ROWS * PHD_ROW_WORDS], int16_t n)
{
    int i, j;
    if (n <= 0) return;
    for (i = 0; i < PHD_ROWS; i++) {
        int16_t *row = tab + i * PHD_ROW_WORDS;
        int16_t held = row[PHD_HOLD0];
        for (j = 0; j < n; j++) {
            int16_t v = row[PHD_PEAK + j];
            if (held < v) held = v;
            else held = (int16_t)(((int32_t)held * PHD_DECAY) >> 16);
            row[PHD_PEAK + j] = held;
        }
        for (j = 0; j < n; j++) {
            int16_t d = (int16_t)(uint16_t)((uint32_t)(uint16_t)row[PHD_PEAK + j] - (uint16_t)row[PHD_DIFF + j]);
            row[PHD_DIFF + j] = d < 0 ? 0 : d;
        }
    }
}
