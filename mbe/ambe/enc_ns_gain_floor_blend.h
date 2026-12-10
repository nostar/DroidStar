/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_NS_GAIN_FLOOR_BLEND_H
#define CLEAN_ENC_NS_GAIN_FLOOR_BLEND_H

#include <stdint.h>

#define NSF_BINS 32

void enc_ns_gain_floor_blend(int16_t g[NSF_BINS], int16_t level, int16_t a, uint32_t mask);

#endif
