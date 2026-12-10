/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_PHASE_REGEN_H
#define CLEAN_DEC_PHASE_REGEN_H

#include <stdint.h>
#include "dec_phase_logamp_pad.h"
#include "dec_phase_regen_hilbert.h"

#define DEC_PHASE_MAX_L (DEC_PHASE_PAD_LEN - 39)

void dec_phase_regen(int16_t *phi, const int16_t *amp, int L);

#endif
