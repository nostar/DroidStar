/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dct_rfft_inverse.h"
#include "dct_rfft_split.h"
#include "dct_cfft_bfp.h"

int16_t dct_rfft_inverse(int16_t *x, int log2n, int nyq_sep, int16_t scale)
{
    if (nyq_sep == 0) x[1] = 0;
    scale = dct_rfft_split(x, log2n, 1, nyq_sep, scale);
    scale = dct_cfft_bfp(x, log2n - 1, scale);
    return (int16_t)(uint16_t)((uint32_t)(uint16_t)scale - (uint32_t)(log2n - 1));
}
