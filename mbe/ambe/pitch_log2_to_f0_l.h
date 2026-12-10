/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_LOG2_TO_F0_L_H
#define CLEAN_PITCH_LOG2_TO_F0_L_H

#include <stdint.h>

void pitch_log2_to_f0_l(int16_t x, int16_t l_gain, int16_t *f0, int16_t *l);

#endif
