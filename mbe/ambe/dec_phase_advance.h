/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_PHASE_ADVANCE_H
#define CLEAN_DEC_PHASE_ADVANCE_H

#include <stdint.h>

int32_t dec_phase_advance(int16_t cur, int16_t prev, int16_t voiced, int16_t on, int16_t n,
                          int32_t phase, int16_t *sel, int16_t *diff, int16_t *halved, int16_t *doubled);

#endif
