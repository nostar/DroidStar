/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_LOOKAHEAD_SELECT_H
#define CLEAN_PITCH_LOOKAHEAD_SELECT_H

#include <stdint.h>

enum { LOOKAHEAD_MIX = 0, LOOKAHEAD_PREV = -1, LOOKAHEAD_NEXT = 1 };

int pitch_lookahead_choice(int16_t s_prev, int16_t s_next);

void pitch_lookahead_select(int16_t score[3], int16_t val[3]);

#endif
