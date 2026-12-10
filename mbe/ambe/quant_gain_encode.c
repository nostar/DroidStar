/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_gain_encode.h"
#include "fix_log2_q.h"
#include "quant_vq_embedded_enc.h"
#include "tab_gain_vq.h"
#include "tab_gain_steps.h"

enum { GAIN_DIM = 1, GAIN_CB_BITS = 5, GAIN_CB_STRIDE = 1, GAIN_LOG2_E = 15, GAIN_LOG2_Q = 5 };

int quant_gain_encode(int16_t *gain, int16_t L, int bits, uint16_t **cur)
{
    int16_t lg = fix_log2_q(L, GAIN_LOG2_E, GAIN_LOG2_Q);
    int16_t x = (int16_t)(uint16_t)((uint32_t)(uint16_t)*gain + (uint16_t)lg);
    int idx = quant_vq_embedded_enc(&x, GAIN_DIM, (const int16_t *)tab_gain_vq, GAIN_CB_STRIDE, GAIN_CB_BITS, bits,
                                    (const int16_t *)tab_gain_steps, cur);
    *gain = (int16_t)(uint16_t)((uint32_t)(uint16_t)x - (uint16_t)lg);
    return idx;
}
