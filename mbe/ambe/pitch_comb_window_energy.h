/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_COMB_WINDOW_ENERGY_H
#define CLEAN_PITCH_COMB_WINDOW_ENERGY_H

#include <stdint.h>

#define PCWE_BINS 128

int pitch_comb_window_energy_reads(int32_t num, int16_t den, int16_t shift, uint8_t used[PCWE_BINS]);

int pitch_comb_window_energy(const int32_t spec[PCWE_BINS], int32_t num, int16_t den, int16_t shift,
                             int32_t *start, int16_t *exp, int16_t *value);

#endif
