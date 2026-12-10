/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_BAND_ENERGIES_FIXED_H
#define CLEAN_SPEC_BAND_ENERGIES_FIXED_H

#include <stdint.h>

#define SBEF_BINS 128

int spec_band_energies_fixed_reads(int16_t t0, int16_t nb, uint8_t used[SBEF_BINS]);

int spec_band_energies_fixed(int32_t mant[], int16_t exp[], const int32_t spec[SBEF_BINS],
                             int16_t t0, int16_t nb);

#endif
