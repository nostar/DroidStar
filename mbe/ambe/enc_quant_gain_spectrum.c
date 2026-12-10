/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_quant_gain_spectrum.h"
#include "quant_gain_mean_encode.h"
#include "quant_spec_gain_closed_loop.h"
#include "dec_params_commit.h"
#include "tab_vq_bits.h"

int enc_quant_gain_spectrum(int16_t p[DP_WORDS], uint16_t q[QP_WORDS], int closed, int ia, int ib,
                            uint16_t **cur)
{
    int16_t gain = 0;
    int l = p[DP_L];

    if (l < 9 || l > DP_NAMP) return -1;
    if (!closed) (void)quant_gain_mean_encode(p + DP_AMP, l, tab_vq_bits[0], &gain, cur);
    if (quant_spec_gain_closed_loop(p, &gain, q, closed, ia, ib, cur) < 0) return -1;
    q[QP_W9] = (uint16_t)gain;
    (void)dec_params_commit(q, (const uint16_t *)p, 1);
    return 0;
}
