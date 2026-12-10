/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TF_PEAK_TRACK_H
#define CLEAN_ENC_TF_PEAK_TRACK_H

#include <stdint.h>

enum {
    TFPK_POS = 0,
    TFPK_RATIO = 5,
    TFPK_LEVEL = 10,
    TFPK_EXP = 15,
    TFPK_HIST = 5,
    TFPK_BAND = 20,
    TFPK_BANDS = 8,
    TFPK_EXP_B = 60,
    TFPK_WORDS = 61
};

enum {
    TFPK_ROWS = 16,
    TFPK_A_STRIDE = 26,
    TFPK_B_STRIDE = 24,
    TFPK_N_MIN = 18,
    TFPK_N_MAX = 22
};

void enc_tf_peak_track(int16_t st[TFPK_WORDS],
                               int16_t a[TFPK_ROWS][TFPK_A_STRIDE], int16_t ea,
                               int16_t b[TFPK_ROWS][TFPK_B_STRIDE], int n);

#endif
