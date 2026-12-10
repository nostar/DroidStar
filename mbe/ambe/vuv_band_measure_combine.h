/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_BAND_MEASURE_COMBINE_H
#define CLEAN_VUV_BAND_MEASURE_COMBINE_H

#include <stdint.h>

#define VUV_BANDS 8

void vuv_band_measure_combine(int16_t out[VUV_BANDS], int16_t out_e[VUV_BANDS],
                              const int16_t ma[VUV_BANDS], const int16_t mb[VUV_BANDS],
                              const int16_t wa[VUV_BANDS], int16_t wa_exp,
                              const int16_t wb[VUV_BANDS], int16_t wb_exp, int16_t gain);

#endif
