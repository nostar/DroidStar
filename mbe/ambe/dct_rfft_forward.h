/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DCT_RFFT_FORWARD_H
#define CLEAN_DCT_RFFT_FORWARD_H

#include <stdint.h>

int16_t dct_rfft_forward(int16_t *x, int log2n, int nyq_sep, int16_t scale);

#endif
