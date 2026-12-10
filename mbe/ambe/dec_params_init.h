/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_PARAMS_INIT_H
#define CLEAN_DEC_PARAMS_INIT_H

#include <stdint.h>

enum dec_params_word {
    DP_MODE = 0x00,
    DP_W1   = 0x01,
    DP_L    = 0x02,
    DP_W3   = 0x03,
    DP_VUV  = 0x04,
    DP_F0   = 0x06,
    DP_W7   = 0x07,
    DP_AMP  = 0x08,
    DP_NAMP = 56,
    DP_PTR  = 0x40,
    DP_W42  = 0x42,
    DP_WORDS = 0x43
};

void dec_params_init(uint16_t p[DP_WORDS]);

#endif
