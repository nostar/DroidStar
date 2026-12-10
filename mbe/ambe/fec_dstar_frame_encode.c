/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_dstar_frame_encode.h"
#include "bits_interleave_gather.h"

void fec_dstar_frame_encode(const uint16_t in[FEC_FRAME_IN_WORDS], uint16_t frame[FEC_FRAME_OUT_WORDS])
{
    uint16_t coded[FEC_FRAME_OUT_WORDS];
    fec_encode_frame(in, coded);
    bits_interleave_gather(frame, coded, FEC_FRAME_OUT_WORDS, FEC_DSTAR_INTERLEAVE_STEP);
}
