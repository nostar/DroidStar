/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_HOC_ENCODE_H
#define CLEAN_QUANT_HOC_ENCODE_H

#include <stdint.h>

#define QUANT_HOC_BLOCKS 4

void quant_hoc_encode(int16_t *coef, const int16_t len[QUANT_HOC_BLOCKS], uint16_t **cur);

#endif
