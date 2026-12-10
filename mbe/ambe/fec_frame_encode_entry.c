/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_frame_encode_entry.h"

void fec_frame_encode_entry(const uint16_t in[FEC_FRAME_IN_WORDS], uint16_t frame[FEC_FRAME_OUT_WORDS])
{
    fec_dstar_frame_encode(in, frame);
}
