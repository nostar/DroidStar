/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_PEAK_HOLD_DIFF_H
#define CLEAN_ENC_PEAK_HOLD_DIFF_H

#include <stdint.h>

enum {
    PHD_ROWS = 15,
    PHD_ROW_WORDS = 26,
    PHD_DIFF = 0,
    PHD_HOLD0 = 3,
    PHD_PEAK = 4,
    PHD_MAX_N = 22
};

void enc_peak_hold_diff(int16_t tab[PHD_ROWS * PHD_ROW_WORDS], int16_t n);

#endif
