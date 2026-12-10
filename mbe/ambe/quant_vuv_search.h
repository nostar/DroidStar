/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_VUV_SEARCH_H
#define CLEAN_QUANT_VUV_SEARCH_H

#include <stdint.h>

#define QVS_BANDS 16

int quant_vuv_search(int16_t *best, const int16_t x[QVS_BANDS], const int16_t y[QVS_BANDS],
                     const int16_t w[QVS_BANDS], int16_t mode, int16_t size_mode, uint32_t prev);

#endif
