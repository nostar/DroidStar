/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_FRAME_UNPACK_H
#define CLEAN_DEC_FRAME_UNPACK_H

#include <stdint.h>
#include "dec_params_init.h"
#include "dec_state_init.h"
#include "dec_tone_params_init.h"

#define DFU_FRAME_WORDS 72

enum dfu_state {
    DFU_REPEAT_SRC = DS_PARAMS_A,
    DFU_MUTE_SRC   = DS_PARAMS_B,
    DFU_FORCE_BAD  = 0x310,
    DFU_HIST       = DS_W_3BE,
    DFU_W_3BF      = DS_W_3BF
};

enum dfu_flag {
    DFU_F_ERASED = 0x0004,
    DFU_F_LOST   = 0x0008,
    DFU_F_TONE   = 0x4000
};

enum {
    DFU_OK = 0,
    DFU_NEED = 1,
    DFU_BAD = -1
};

struct dfu_masks {
    uint8_t svalid[DS_WORDS], pvalid[DP_WORDS];
    int fvalid;
    uint8_t sneed[DS_WORDS], pneed[DP_WORDS];
    int fneed;
    uint8_t sdef[DS_WORDS], pdef[DP_WORDS], prevdef[DP_WORDS];
    int fdef;
};

int dec_frame_unpack(uint16_t st[DS_WORDS], uint16_t frame[DFU_FRAME_WORDS], uint16_t p[DP_WORDS],
                     uint16_t prev[DP_WORDS], int16_t flags, int16_t t1, int16_t *code, struct dfu_masks *m);

#endif
