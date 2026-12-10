/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_hoc_encode.h"
#include "quant_vq_embedded_enc.h"
#include "bits_write_field.h"
#include "tab_vq_bits.h"
#include "tab_hoc_vq.h"
#include "tab_hoc_steps.h"

enum {
    HOC_MAXDIM = 4,
    HOC_CB_BITS = 4,
    HOC_CB_STRIDE = 4,
    HOC_CB_WORDS = 64,
    HOC_STEP_WORDS = 4,
    HOC_BITS_AT = 3,
    HOC_SKIP = 2
};

void quant_hoc_encode(int16_t *coef, const int16_t len[QUANT_HOC_BLOCKS], uint16_t **cur)
{
    int k, off = 0;
    for (k = 0; k < QUANT_HOC_BLOCKS; k++) {
        int j = len[k], bits = tab_vq_bits[HOC_BITS_AT + k];
        int n = (int16_t)(uint16_t)((uint32_t)(uint16_t)j - HOC_SKIP);
        if (n > 0) {
            int dim = n <= HOC_MAXDIM ? n : HOC_MAXDIM;
            (void)quant_vq_embedded_enc(coef + off + HOC_SKIP, dim, (const int16_t *)tab_hoc_vq + HOC_CB_WORDS * k,
                                        HOC_CB_STRIDE, HOC_CB_BITS, bits,
                                        (const int16_t *)tab_hoc_steps + HOC_STEP_WORDS * k, cur);
        } else {
            bits_write_field(cur, bits, 0);
        }
        off += j;
    }
}
