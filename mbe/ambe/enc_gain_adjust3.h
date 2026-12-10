/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_GAIN_ADJUST3_H
#define CLEAN_ENC_GAIN_ADJUST3_H

#include <stdint.h>

enum { GA3_W0 = 0, GA3_W1 = 1, GA3_W2 = 2, GA3_NW = 3 };

extern const int ga3_woff[3];

void enc_gain_adjust3_consts(int k, int16_t *limit, int16_t *cap, int16_t *slope);

int16_t enc_gain_adjust3_used2(int16_t t0);

void enc_gain_adjust3(int16_t w[GA3_NW], const int16_t lvl_m[5], const int16_t lvl_e[5],
                              const int16_t used[3], int16_t t0);

#endif
