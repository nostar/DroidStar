/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_BAND_MEASURES_H
#define CLEAN_VUV_BAND_MEASURES_H

#include <stdint.h>

#define VUV_BANDS 8

void vuv_band_edges(int16_t f0, int16_t l_max, int16_t first[VUV_BANDS], int16_t last[VUV_BANDS],
                    int *shift);

void vuv_band_measures(int16_t score_min[VUV_BANDS], const int32_t *num, int16_t e_num,
                       const int32_t *den, int16_t e_den, int16_t f0, int16_t l_max);

#endif
