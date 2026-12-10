/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_DSTAR_FRAME_DECODE_H
#define CLEAN_FEC_DSTAR_FRAME_DECODE_H

#include <stdint.h>
#include "fec_frame_decode.h"

enum {
    FEC_DSTAR_DEINTERLEAVE_STEP = 12,
    FEC_DSTAR_LOST_MASK = 12,
    FEC_DSTAR_LOST_FLAGS = 4
};

int fec_dstar_frame_decode(const uint16_t frame[FEC_DEC_SOFT], int flags, int b,
                           uint16_t bits[FEC_DEC_BITS], uint16_t st[FEC_ST_WORDS]);

#endif
