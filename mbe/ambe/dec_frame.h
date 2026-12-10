/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_FRAME_H
#define CLEAN_DEC_FRAME_H

#include <stdint.h>
#include "dec_params_init.h"
#include "dec_state_init.h"
#include "dec_frame_unpack.h"

#define DF_N_LO  76
#define DF_N_HI  84
#define DF_REC   0x1F4
#define DF_B8_VAL 80
#define DF_LOCAL_WORDS 69

enum {
    DF_OK = 0,
    DF_NEED = 1,
    DF_BAD = -1
};

struct df_masks {
    uint8_t svalid[DS_WORDS], lvalid[DP_WORDS];
    int fvalid;
    uint8_t sneed[DS_WORDS], lneed[DP_WORDS];
    int fneed;
    uint8_t sdef[DS_WORDS], ldef[DP_WORDS];
    int fdef;
};

int dec_frame(int16_t pcm[DF_N_HI], int *n, int16_t n_req, int16_t flags, int16_t half,
              uint16_t st[DS_WORDS], uint16_t frame[DFU_FRAME_WORDS], uint16_t loc[DP_WORDS],
              int16_t *code, struct df_masks *m);

#endif
