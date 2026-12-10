/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_STATE_INIT_H
#define CLEAN_DEC_STATE_INIT_H

#include <stdint.h>
#include "dec_params_init.h"
#include "quant_params_init.h"
#include "dec_tone_params_init.h"

enum dec_state_word {
    DS_DBL0       = 0x000,
    DS_DBL_N      = 12,
    DS_ZERO_A     = 0x00C,
    DS_ZERO_A_N   = 168,
    DS_DBL_B4     = 0x0B4,
    DS_W_B6       = 0x0B6,
    DS_W_B7       = 0x0B7,
    DS_W_B8       = 0x0B8,
    DS_ZERO_B     = 0x0B9,
    DS_ZERO_B_N   = 56,
    DS_W_F1       = 0x0F1,
    DS_ZERO_C     = 0x0F2,
    DS_ZERO_C_N   = 257,
    DS_PARAMS_A   = 0x238,
    DS_PARAMS_B   = 0x27C,
    DS_QPARAMS    = 0x2C0,
    DS_SEED       = 0x312,
    DS_NOISE      = 0x313,
    DS_NOISE_N    = 84,
    DS_ZERO_D     = 0x367,
    DS_ZERO_D_N   = 84,
    DS_W_3BB      = 0x3BB,

    DS_W_3BE      = 0x3BE,
    DS_W_3BF      = 0x3BF,
    DS_LEVEL      = 0x3C0,
    DS_W_3C1      = 0x3C1,
    DS_W_3C2      = 0x3C2,
    DS_WORDS      = 0x3C3
};

int16_t dec_state_init(uint16_t st[DS_WORDS]);

#endif
