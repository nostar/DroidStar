/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_dstar_frame_decode.h"
#include "bits_deinterleave_scatter.h"

int fec_dstar_frame_decode(const uint16_t frame[FEC_DEC_SOFT], int flags, int b,
                           uint16_t bits[FEC_DEC_BITS], uint16_t st[FEC_ST_WORDS])
{
    uint16_t buf[FEC_DEC_SOFT];
    int16_t soft[FEC_DEC_SOFT];
    int i;

    if (flags & FEC_DSTAR_LOST_MASK) {
        st[FEC_ST_TOTAL] = 0;
        st[FEC_ST_ERR0] = 0;
        st[FEC_ST_THRESH] = 0;
        st[FEC_ST_FLAGS] = FEC_DSTAR_LOST_FLAGS;
        return FEC_DSTAR_LOST_FLAGS;
    }
    bits_deinterleave_scatter(buf, frame, FEC_DEC_SOFT, FEC_DSTAR_DEINTERLEAVE_STEP);
    for (i = 0; i < FEC_DEC_SOFT; i++) soft[i] = (int16_t)buf[i];
    if (fec_frame_decode(soft, b, bits, st))
        return -1;
    return st[FEC_ST_FLAGS];
}
