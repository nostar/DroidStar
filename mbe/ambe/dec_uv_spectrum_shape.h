/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_UV_SPECTRUM_SHAPE_H
#define CLEAN_DEC_UV_SPECTRUM_SHAPE_H

#include <stdint.h>
#include "dec_params_init.h"

#define DUSS_MAX_L DP_NAMP

void dec_uv_band_edges(int16_t *hi, int16_t f0, int16_t n_fft, int L);

int dec_uv_spectrum_shape(int16_t *spec, int nspec, const uint16_t p[DP_WORDS], const int16_t *flags,
                          int16_t n_fft, int16_t gain, int16_t k, uint16_t *count_word, int16_t *nuv);

#endif
