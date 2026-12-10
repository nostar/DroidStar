/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_GAIN_ENCODE_H
#define CLEAN_QUANT_GAIN_ENCODE_H

#include <stdint.h>

int quant_gain_encode(int16_t *gain, int16_t L, int bits, uint16_t **cur);

#endif
