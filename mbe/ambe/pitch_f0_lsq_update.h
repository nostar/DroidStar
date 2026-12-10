/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_F0_LSQ_UPDATE_H
#define CLEAN_PITCH_F0_LSQ_UPDATE_H

#include <stdint.h>

enum {
    F0LSQ_F0 = 0, F0LSQ_F0_EXP = 1,
    F0LSQ_W = 2, F0LSQ_W_EXP = 3,
    F0LSQ_POS = 4, F0LSQ_POS_EXP = 5,
    F0LSQ_NUM = 6, F0LSQ_NUM_EXP = 7,
    F0LSQ_DEN = 8, F0LSQ_DEN_EXP = 9,
    F0LSQ_WORDS = 10
};

int pitch_f0_lsq_update(int16_t st[F0LSQ_WORDS], int16_t k);

#endif
