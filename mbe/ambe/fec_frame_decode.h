/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_FRAME_DECODE_H
#define CLEAN_FEC_FRAME_DECODE_H

#include <stdint.h>
#include "fec_state_init.h"
#include "fec_golay_c0_c1_decode.h"
#include "fec_frame_quality_update.h"

#define FEC_DEC_SOFT 72
#define FEC_DEC_BITS 48

enum fec_dec_word {
    FEC_ST_METRIC0 = 6,
    FEC_ST_NFLIP1 = 7
};

int fec_frame_decode(int16_t soft[FEC_DEC_SOFT], int b, uint16_t bits[FEC_DEC_BITS],
                     uint16_t st[FEC_ST_WORDS]);

#endif
