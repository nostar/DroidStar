/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_NS_SPEC_SUB_GAIN_H
#define CLEAN_ENC_NS_SPEC_SUB_GAIN_H

#include <stdint.h>

#define NSS_BINS 32

void enc_ns_spec_sub_gain(int16_t g[NSS_BINS], const int16_t x[NSS_BINS], const int16_t n[NSS_BINS],
                          uint32_t mask, int16_t e_x, int16_t e_n);

#endif
