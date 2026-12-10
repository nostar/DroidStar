/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DCT_CFFT_BFP_H
#define CLEAN_DCT_CFFT_BFP_H

#include <stdint.h>

int16_t dct_cfft_bfp(int16_t *x, int log2n, int16_t scale);

#endif
