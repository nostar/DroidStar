/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_vq_embedded_dec.h"
#include "bits_read_field.h"
#include "quant_scalar_refine_dec.h"
#include "clean.h"

int quant_vq_embedded_dec(int16_t *out, int dim, const int16_t *cb, int stride, int cb_bits, int bits,
                          const int16_t *step, const uint16_t **cur)
{
    int vq_bits = cb_bits;
    uint16_t idx;
    const int16_t *cw;

    stride &= 0xFFFF;
    if (bits < cb_bits) {
        stride = (int)(uint16_t)((uint32_t)stride << (cb_bits - bits));
        vq_bits = bits;
    }
    idx = bits_read_field(cur, vq_bits);
    cw = cb + (uint16_t)((uint32_t)idx * (uint32_t)stride);
    if (bits == vq_bits)
        util_copy16((uint16_t *)out, (const uint16_t *)cw, dim);
    else
        quant_scalar_refine_dec(out, cw, step, (int16_t)dim, (int16_t)(bits - vq_bits), cur);
    return idx;
}
