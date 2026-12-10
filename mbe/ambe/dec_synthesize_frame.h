/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_SYNTHESIZE_FRAME_H
#define CLEAN_DEC_SYNTHESIZE_FRAME_H

#include <stdint.h>
#include "dec_params_init.h"
#include "dec_state_init.h"

#define DSF_MIN_N 80
#define DSF_MAX_N 84
#define DSF_SHIFT 2

enum dsf_state {
    DSF_HPF        = DS_DBL0,
    DSF_VS         = DS_ZERO_A,
    DSF_PHASE      = DS_ZERO_B,
    DSF_PREV       = DS_PARAMS_A,
    DSF_SAVED      = DS_PARAMS_B,
    DSF_PITCH_HIST = 0x308,
    DSF_UV         = DS_SEED,
    DSF_FLAGS      = DS_W_3BE,
    DSF_LEVEL      = DS_LEVEL,
    DSF_ENH_M      = DS_W_3C1,
    DSF_ENH_E      = DS_W_3C2
};

enum {
    DSF_OK = 0,
    DSF_NEED = 1,
    DSF_BAD = -1
};

int dec_synthesize_frame(int16_t *pcm, int n, int16_t repeat, uint16_t p[DP_WORDS], uint16_t st[DS_WORDS],
                         const uint8_t pvalid[DP_WORDS], const uint8_t svalid[DS_WORDS],
                         uint8_t pneed[DP_WORDS], uint8_t sneed[DS_WORDS],
                         uint8_t pdef[DP_WORDS], uint8_t sdef[DS_WORDS]);

#endif
