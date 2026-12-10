/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_BAND_SOFT_VALUE_H
#define CLEAN_VUV_BAND_SOFT_VALUE_H

#include <stdint.h>

#define VUV_SOFT_BANDS 8

void vuv_band_soft_value(int16_t out[VUV_SOFT_BANDS], int16_t flag_out[VUV_SOFT_BANDS],
                         const int16_t flag[VUV_SOFT_BANDS], const int32_t x[VUV_SOFT_BANDS],
                         const int16_t shift[VUV_SOFT_BANDS]);

#endif
