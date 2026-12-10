/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_SPECTRAL_CHECK_H
#define CLEAN_PITCH_SPECTRAL_CHECK_H

#include <stdint.h>
#include "pitch_comb_window_energy.h"

#define PSC_FAIL (-1)

int16_t pitch_spectral_check(const int32_t spec[PCWE_BINS], int16_t p, int16_t sh, int *bad);

int pitch_spectral_check_reads(const int32_t spec[PCWE_BINS], int16_t p, int16_t sh, uint8_t used[PCWE_BINS]);

#endif
