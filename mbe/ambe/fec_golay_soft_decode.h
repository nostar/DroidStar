/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_GOLAY_SOFT_DECODE_H
#define CLEAN_FEC_GOLAY_SOFT_DECODE_H

#include <stdint.h>
#include "fec_chase_test_patterns.h"

#define FEC_GOLAY_SOFT_BITS 24

uint32_t fec_golay_soft_decode(uint32_t cand[FEC_CHASE_PATTERNS], const int16_t *soft, int b,
                               int16_t *errors, int *ok);

#endif
