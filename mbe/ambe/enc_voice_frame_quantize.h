/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VOICE_FRAME_QUANTIZE_H
#define CLEAN_ENC_VOICE_FRAME_QUANTIZE_H

#include <stdint.h>
#include "dec_params_init.h"
#include "enc_state_init.h"
#include "enc_spec_amps_stage.h"

#define EVFQ_FRAME_BITS 72
#define EVFQ_SIL_WORDS  16

enum enc_ptab_target {
    EPT_TO_B = 0x327, EPT_TO_A = 0x34f, EPT_TO_VAL = 0x31d, EPT_TO_SCORE = 0x322, EPT_TO_X = 0x390,
    EPT_TO_SPEC = 0x00c, EPT_TO_EXP = 0x312, EPT_TO_NS_LEVEL = 0x437, EPT_TO_NS_STATE = 0x991
};

enum { EVFQ_OK = 0, EVFQ_NEED = 1, EVFQ_BAD = -1 };

struct evfq_io {
    uint16_t st[ENC_ST_WORDS];
    uint8_t st_valid[ENC_ST_WORDS], st_need[ENC_ST_WORDS], st_def[ENC_ST_WORDS];
    uint16_t p0[DP_WORDS], p1[DP_WORDS];
    uint8_t p0_valid[DP_WORDS], p0_need[DP_WORDS], p0_def[DP_WORDS];
    uint8_t p1_valid[DP_WORDS], p1_need[DP_WORDS], p1_def[DP_WORDS];
    uint16_t pt[EPT_WORDS];
    uint8_t pt_valid[EPT_WORDS], pt_need[EPT_WORDS];
    uint16_t sil[EVFQ_SIL_WORDS];
    uint8_t sil_valid[EVFQ_SIL_WORDS], sil_need[EVFQ_SIL_WORDS];
    uint32_t st_addr;
    uint16_t bits[EVFQ_FRAME_BITS];
};

int enc_voice_frame_quantize(struct evfq_io *io, int16_t type);

#endif
