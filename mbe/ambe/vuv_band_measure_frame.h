/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_BAND_MEASURE_FRAME_H
#define CLEAN_VUV_BAND_MEASURE_FRAME_H

#include <stdint.h>
#include "vuv_band_measures.h"
#include "spec_harmonic_band_energies.h"

#define VUVF_MAX_BANDS 55

int vuv_band_measure_frame_reads(int16_t f0, uint8_t used[SHBE_BINS], int *nbands);

int vuv_band_measure_frame(int16_t score_min[VUV_BANDS], const int32_t spec[SHBE_BINS], int16_t f0);

#endif
