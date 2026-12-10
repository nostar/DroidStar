/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dct_rfft_forward.h"
#include "dct_rfft_split.h"
#include "dct_cfft_bfp.h"

int16_t dct_rfft_forward(int16_t *x, int log2n, int nyq_sep, int16_t scale)
{
    scale = dct_cfft_bfp(x, log2n - 1, scale);
    scale = dct_rfft_split(x, log2n, 0, nyq_sep, scale);
    if (nyq_sep == 0) x[1] = 0;
    return scale;
}
