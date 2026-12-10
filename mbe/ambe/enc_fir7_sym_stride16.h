/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_FIR7_SYM_STRIDE16_H
#define CLEAN_ENC_FIR7_SYM_STRIDE16_H

#include <stdint.h>

#define FIR7_TAPS 7
#define FIR7_CHANNELS 16

void enc_fir7_sym_stride16(int16_t out[FIR7_CHANNELS], const int16_t *x, const int16_t h[FIR7_TAPS]);

#endif
