/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_INDEX_TO_F0_L_H
#define CLEAN_PITCH_INDEX_TO_F0_L_H

#include <stdint.h>

int16_t pitch_index_to_f0_l(int16_t b0, int16_t scale, int16_t l_gain, int16_t *f0, int16_t *l);

#endif
