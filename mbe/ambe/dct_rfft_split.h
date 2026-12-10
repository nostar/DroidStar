/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DCT_RFFT_SPLIT_H
#define CLEAN_DCT_RFFT_SPLIT_H

#include <stdint.h>

int16_t dct_rfft_split(int16_t *x, int log2n, int inverse, int nyq_sep, int16_t scale);

#endif
