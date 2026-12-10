/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_MEDIAN3_SMOOTH_H
#define CLEAN_VUV_MEDIAN3_SMOOTH_H

#include <stdint.h>

void vuv_median3_smooth(int32_t out[8], const int16_t cur[8], const int16_t lo_nb[8],
                        const int16_t hi_nb[8], uint16_t mask, int16_t d, int16_t k);

#endif
