/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_LOG2_TO_LINEAR_H
#define CLEAN_SPEC_LOG2_TO_LINEAR_H

#include <stdint.h>

#define SPEC_L2L_N 56

void spec_log2_to_linear(int16_t x[SPEC_L2L_N], int n, int16_t *exp_out);

#endif
