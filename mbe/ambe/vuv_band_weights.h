/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_BAND_WEIGHTS_H
#define CLEAN_VUV_BAND_WEIGHTS_H

#include <stdint.h>

#define VUV_WEIGHT_BANDS 8

void vuv_band_weights(int16_t w[VUV_WEIGHT_BANDS], const int16_t x[VUV_WEIGHT_BANDS],
                      int16_t upper_penalty);

#endif
