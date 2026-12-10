/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_NS_SMOOTH_GAIN_3X3_H
#define CLEAN_ENC_NS_SMOOTH_GAIN_3X3_H

#include <stdint.h>

#define NSG_BINS 30
#define NSG_ROW 32
#define NSG_CUR 33

void enc_ns_smooth_gain_3x3(int16_t cur[NSG_CUR], int16_t prev1[NSG_ROW], int16_t prev2[NSG_ROW]);

#endif
