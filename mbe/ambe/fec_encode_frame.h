/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_ENCODE_FRAME_H
#define CLEAN_FEC_ENCODE_FRAME_H

#include <stdint.h>

#define FEC_FRAME_IN_WORDS  48
#define FEC_FRAME_OUT_WORDS 72

void fec_encode_frame(const uint16_t in[FEC_FRAME_IN_WORDS], uint16_t out[FEC_FRAME_OUT_WORDS]);

#endif
