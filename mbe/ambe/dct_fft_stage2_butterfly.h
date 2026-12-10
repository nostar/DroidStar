/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DCT_FFT_STAGE2_BUTTERFLY_H
#define CLEAN_DCT_FFT_STAGE2_BUTTERFLY_H

#include <stdint.h>

void dct_fft_stage2_butterfly(int16_t *x, int n, int shift);

#endif
