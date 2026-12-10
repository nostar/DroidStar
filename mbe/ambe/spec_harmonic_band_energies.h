/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_HARMONIC_BAND_ENERGIES_H
#define CLEAN_SPEC_HARMONIC_BAND_ENERGIES_H

#include <stdint.h>

#define SHBE_BINS 128
#define SHBE_MAX_BANDS 64

int spec_harmonic_band_energies_reads(int16_t f0, uint8_t used[SHBE_BINS], int *nbands);

int spec_harmonic_band_energies(int32_t mant[SHBE_MAX_BANDS], int16_t exp[SHBE_MAX_BANDS],
                                const int32_t spec[SHBE_BINS], int16_t f0);

#endif
