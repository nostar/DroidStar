/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_scalar_dec_block.h"
#include "bits_read_field.h"
#include "quant_uniform_recon.h"

void quant_scalar_dec_block(int16_t *out, const int16_t *x, const int16_t *pred,
                            int16_t count, int16_t nbits, int16_t scale,
                            const uint16_t **cur)
{
    int16_t n1 = nbits < QSD_MAX_BITS ? nbits : QSD_MAX_BITS;
    int16_t skip = (int16_t)(uint16_t)((uint16_t)nbits - (uint16_t)n1);
    int16_t nlev = n1 >= 0 ? (int16_t)(1 << n1) : 0;
    int i;

    for (i = 0; i < count; i++) {
        int32_t p = (int32_t)(uint32_t)(((uint64_t)(2 * (int64_t)x[i] * scale)) & 0xFFFFFFFFu);
        int16_t step = (int16_t)(p >> 19);
        int16_t k = (int16_t)bits_read_field(cur, n1);
        int16_t v;
        if (skip > 0) (void)bits_read_field(cur, skip);
        v = quant_uniform_recon(k, nlev, step, n1);
        out[i] = (int16_t)(uint16_t)((uint16_t)v + (uint16_t)pred[i]);
    }
}
