/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_CENTROID7_Q8_H
#define CLEAN_ENC_CENTROID7_Q8_H

#include <stdint.h>

enum { CENTROID_TAPS = 7, CENTROID_NONE = 1024 };

int16_t enc_centroid7_q8(const int32_t w[CENTROID_TAPS], int16_t den, int16_t e_num, int16_t e_den);

#endif
