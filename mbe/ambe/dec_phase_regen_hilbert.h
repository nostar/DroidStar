/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_PHASE_REGEN_HILBERT_H
#define CLEAN_DEC_PHASE_REGEN_HILBERT_H

#include <stdint.h>

#define DEC_PHASE_OUT 56

void dec_phase_regen_hilbert(int16_t *phi, const int16_t *buf, int n);

#endif
