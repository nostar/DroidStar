/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_VUV_ENCODE_H
#define CLEAN_QUANT_VUV_ENCODE_H

#include <stdint.h>
#include "quant_vuv_search.h"

int quant_vuv_encode(uint32_t *mask, uint32_t *pattern, int16_t *index, int16_t frame_type,
                     int16_t mode, int16_t size_mode, uint32_t prev,
                     const int16_t x[QVS_BANDS], const int16_t y[QVS_BANDS], const int16_t w[QVS_BANDS]);

#endif
