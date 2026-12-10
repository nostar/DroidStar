/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_LEVEL_ATTEN_GAIN_H
#define CLEAN_ENC_LEVEL_ATTEN_GAIN_H

#include <stdint.h>

enum { ATT_A0 = 0x9a, ATT_A1 = 0x9b, ATT_B0 = 0x89, ATT_B1 = 0x91 };

int16_t enc_level_atten_gain(int16_t *gain_m, int16_t sel, int16_t a0, int16_t a1, int16_t b0, int16_t b1);

#endif
