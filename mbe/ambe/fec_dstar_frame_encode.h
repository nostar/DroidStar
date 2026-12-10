/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_DSTAR_FRAME_ENCODE_H
#define CLEAN_FEC_DSTAR_FRAME_ENCODE_H

#include <stdint.h>
#include "fec_encode_frame.h"

enum { FEC_DSTAR_INTERLEAVE_STEP = 12 };

void fec_dstar_frame_encode(const uint16_t in[FEC_FRAME_IN_WORDS], uint16_t frame[FEC_FRAME_OUT_WORDS]);

#endif
