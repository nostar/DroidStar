/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_OSC_PHASE_STEP_H
#define CLEAN_DEC_OSC_PHASE_STEP_H

#include <stdint.h>

int64_t dec_osc_phase_step(int32_t *phase, int16_t inc, const int16_t tab[257]);

#endif
