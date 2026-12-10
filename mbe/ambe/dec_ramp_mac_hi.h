/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_RAMP_MAC_HI_H
#define CLEAN_DEC_RAMP_MAC_HI_H

#include <stdint.h>

void dec_ramp_mac_hi(int32_t *y, const int32_t *x, int n, int16_t step_hi, int16_t shift);

#endif
