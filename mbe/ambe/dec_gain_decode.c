/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_gain_decode.h"
#include "fix_log2_q.h"
#include "quant_vq_embedded_dec.h"
#include "tab_gain_vq.h"
#include "tab_gain_steps.h"

enum { GAIN_DIM = 1, GAIN_CB_BITS = 5, GAIN_CB_STRIDE = 1, GAIN_LOG2_E = 15, GAIN_LOG2_Q = 5 };

int16_t dec_gain_decode(int bits, int16_t L, const uint16_t **cur)
{
    int16_t x = 0, lg, g;
    (void)quant_vq_embedded_dec(&x, GAIN_DIM, (const int16_t *)tab_gain_vq, GAIN_CB_STRIDE, GAIN_CB_BITS, bits,
                                (const int16_t *)tab_gain_steps, cur);
    lg = fix_log2_q(L, GAIN_LOG2_E, GAIN_LOG2_Q);
    g = (int16_t)(uint16_t)((uint32_t)(uint16_t)x - (uint16_t)lg);
    if (g >= DEC_GAIN_MAX + 1) return DEC_GAIN_MAX;
    return g < DEC_GAIN_MIN ? DEC_GAIN_MIN : g;
}
