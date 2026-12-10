/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DSTAR_GOLAY_DEC_H
#define CLEAN_DSTAR_GOLAY_DEC_H

#include <stdint.h>
#include "fec_dstar_frame_decode.h"

int dstar_golay_dec(int softness, int flags, uint16_t out[FEC_DEC_BITS],
                    const uint16_t in[FEC_DEC_SOFT], uint16_t rec[FEC_ST_WORDS]);

#endif
