/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_NS_SPEC_MIX_H
#define CLEAN_ENC_NS_SPEC_MIX_H

#include <stdint.h>

#define NSM_BINS 32

int16_t enc_ns_spec_mix(int16_t x[NSM_BINS], const int16_t y[NSM_BINS], int16_t ex, int16_t ey,
                                int sum, int mix);

#endif
