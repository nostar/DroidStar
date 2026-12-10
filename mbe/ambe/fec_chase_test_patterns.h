/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_CHASE_TEST_PATTERNS_H
#define CLEAN_FEC_CHASE_TEST_PATTERNS_H

#include <stdint.h>

#define FEC_CHASE_FLIPS     3
#define FEC_CHASE_PATTERNS  8

int fec_chase_test_patterns(uint32_t out[FEC_CHASE_PATTERNS], const int16_t *soft, int n, int b);

#endif
