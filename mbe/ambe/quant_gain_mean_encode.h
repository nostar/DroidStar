/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_GAIN_MEAN_ENCODE_H
#define CLEAN_QUANT_GAIN_MEAN_ENCODE_H

#include <stdint.h>

#define QGME_HIGH_MEAN 15974
#define QGME_CLIP_DIFF 512

int quant_gain_mean_encode(const int16_t *amps, int l, int bits, int16_t *gain, uint16_t **cur);

#endif
