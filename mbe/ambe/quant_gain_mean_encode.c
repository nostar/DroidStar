/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_gain_mean_encode.h"
#include "util_mean16.h"
#include "quant_gain_encode.h"

int quant_gain_mean_encode(const int16_t *amps, int l, int bits, int16_t *gain, uint16_t **cur)
{
    int16_t mean = util_mean16(amps, l);
    int16_t g = mean;

    (void)quant_gain_encode(&g, (int16_t)l, bits, cur);
    *gain = g;
    return mean > QGME_HIGH_MEAN && (int32_t)mean - (int32_t)g > QGME_CLIP_DIFF;
}
