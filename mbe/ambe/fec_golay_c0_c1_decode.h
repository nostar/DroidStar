/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_GOLAY_C0_C1_DECODE_H
#define CLEAN_FEC_GOLAY_C0_C1_DECODE_H

#include <stdint.h>

#define FEC_C0C1_SOFT 48
#define FEC_C0C1_BITS 24

int fec_golay_c0_c1_decode(int16_t soft[FEC_C0C1_SOFT], int b, uint16_t bits[FEC_C0C1_BITS],
                           int16_t metric[2], int16_t nflip[2]);

#endif
