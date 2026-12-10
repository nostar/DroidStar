/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dstar_golay_dec.h"

int dstar_golay_dec(int softness, int flags, uint16_t out[FEC_DEC_BITS],
                    const uint16_t in[FEC_DEC_SOFT], uint16_t rec[FEC_ST_WORDS])
{
    return fec_dstar_frame_decode(in, flags, softness, out, rec);
}
