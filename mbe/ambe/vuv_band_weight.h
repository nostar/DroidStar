/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_BAND_WEIGHT_H
#define CLEAN_VUV_BAND_WEIGHT_H

#include <stdint.h>

int vuv_band_weight_uses_score(uint16_t mask, int16_t d, int16_t k);
void vuv_band_weight(int32_t out[8], const int16_t x[8], const int16_t score[8],
                             uint16_t mask, int16_t d, int16_t k);

#endif
