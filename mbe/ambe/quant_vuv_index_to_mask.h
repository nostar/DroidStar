/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_VUV_INDEX_TO_MASK_H
#define CLEAN_QUANT_VUV_INDEX_TO_MASK_H

#include <stdint.h>

int quant_vuv_index_to_mask(uint32_t *mask, uint32_t *pattern, int16_t sel, int16_t mode,
                            int16_t size_mode, int16_t idx, uint32_t prev);

#endif
