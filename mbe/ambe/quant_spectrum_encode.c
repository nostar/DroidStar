/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_spectrum_encode.h"
#include "spec_predict_prev.h"
#include "spec_block_lengths.h"
#include "spec_prba_dct_encode.h"
#include "quant_vq_embedded_enc.h"
#include "quant_hoc_encode.h"
#include "spec_prba_hoc_to_log_amps.h"
#include "tab_vq_bits.h"
#include "tab_gain_steps.h"
#include "tab_prba_vq1.h"
#include "tab_prba_vq2.h"

enum {
    PRBA_LO_DIM = 3, PRBA_LO_CB_BITS = 9,
    PRBA_HI_DIM = 4, PRBA_HI_CB_BITS = 7
};

static int16_t half_hi(int64_t v)
{
    int64_t h = v >= 0 ? v / 2 : -((-v + 1) / 2);
    return (int16_t)(uint16_t)((uint64_t)h & 0xFFFFu);
}

int16_t quant_spectrum_encode(int16_t *amps, int16_t *pred, int l, int16_t gain, int16_t rho, const uint16_t *q,
                              int shift_on, int ia, int ib, int32_t *dividend, uint16_t **cur)
{
    int16_t j[SPDE_BLOCKS], prba[SPDE_PRBA], t = 0;
    const int16_t *steps = (const int16_t *)tab_gain_steps;

    spec_predict_prev(pred, (const int16_t *)&q[QP_AMP], l, (int16_t)q[QP_L], rho);
    if (shift_on)
        t = half_hi((int64_t)amps[ia] + amps[ib] - pred[ia] - pred[ib]);
    spec_block_lengths(j, l);
    (void)spec_prba_dct_encode(prba, amps, amps, pred, l, j);

    prba[0] = 0;
    (void)quant_vq_embedded_enc(&prba[1], PRBA_LO_DIM, tab_prba_vq1, PRBA_LO_DIM, PRBA_LO_CB_BITS, tab_vq_bits[1],
                                &steps[1], cur);
    (void)quant_vq_embedded_enc(&prba[4], PRBA_HI_DIM, tab_prba_vq2, PRBA_HI_DIM, PRBA_HI_CB_BITS, tab_vq_bits[2],
                                &steps[4], cur);
    quant_hoc_encode(amps, j, cur);
    *dividend = spec_prba_hoc_to_log_amps(amps, l, gain, prba, amps, j);

    if (!shift_on) return 0;
    return half_hi(2 * (int64_t)t - amps[ia] - amps[ib]);
}
