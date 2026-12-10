/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_GAIN_DECODE_H
#define CLEAN_DEC_GAIN_DECODE_H

#include <stdint.h>

#define DEC_GAIN_MAX 30719
#define DEC_GAIN_MIN (-30720)

int16_t dec_gain_decode(int bits, int16_t L, const uint16_t **cur);

#endif
