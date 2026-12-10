/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_decode_prba_hoc.h"
#include "util_fill16.h"
#include "spec_predict_prev.h"
#include "spec_block_lengths.h"
#include "quant_vq_embedded_dec.h"
#include "bits_read_field.h"
#include "spec_prba_hoc_to_log_amps.h"
#include "tab_vq_bits.h"
#include "tab_gain_steps.h"
#include "tab_hoc_steps.h"
#include "tab_prba_vq1.h"
#include "tab_prba_vq2.h"
#include "tab_hoc_vq.h"

enum {
    PRBA_N = 8,
    HOC_BLOCKS = 4,
    HOC_MAXDIM = 4,
    HOC_CB_BITS = 4,
    HOC_CB_STRIDE = 4,
    HOC_CB_WORDS = 64
};

void spec_decode_prba_hoc(int16_t *pred, int16_t *amps, int l, int16_t gain,
                          const uint16_t *q, const uint16_t **cur)
{
    int16_t j[HOC_BLOCKS], prba[PRBA_N];
    int16_t steps[TAB_GAIN_STEPS_N];
    int k, off, n, nb, i;

    for (i = 0; i < TAB_GAIN_STEPS_N; i++) steps[i] = (int16_t)tab_gain_steps[i];

    util_fill16((uint16_t *)amps, 0, l);
    spec_predict_prev(pred, (const int16_t *)&q[QP_AMP], l, (int16_t)q[QP_L], SPEC_DEC_RHO);
    spec_block_lengths(j, l);

    prba[0] = 0;
    (void)quant_vq_embedded_dec(&prba[1], 3, tab_prba_vq1, 3, 9, tab_vq_bits[1], &steps[1], cur);
    (void)quant_vq_embedded_dec(&prba[4], 4, tab_prba_vq2, 4, 7, tab_vq_bits[2], &steps[4], cur);

    for (k = 0, off = 0; k < HOC_BLOCKS; off += j[k], k++) {
        n = j[k] - 2;
        nb = tab_vq_bits[3 + k];
        if (n > 0) {
            (void)quant_vq_embedded_dec(&amps[off + 2], n > HOC_MAXDIM ? HOC_MAXDIM : n,
                                        &tab_hoc_vq[HOC_CB_WORDS * k], HOC_CB_STRIDE, HOC_CB_BITS, nb,
                                        &tab_hoc_steps[HOC_MAXDIM * k], cur);
        } else {
            if (nb > 16) {
                (void)bits_read_field(cur, 16);
                nb -= 16;
            }
            (void)bits_read_field(cur, nb);
        }
    }
    (void)spec_prba_hoc_to_log_amps(amps, l, gain, prba, amps, j);
}
