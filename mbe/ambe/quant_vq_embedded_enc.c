/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_vq_embedded_enc.h"
#include "quant_vq_nearest.h"
#include "bits_write_field.h"
#include "quant_scalar_refine_enc.h"
#include "clean.h"

int quant_vq_embedded_enc(int16_t *x, int dim, const int16_t *cb, int stride, int cb_bits, int bits,
                          const int16_t *step, uint16_t **cur)
{
    int vq_bits = cb_bits, idx;
    const int16_t *cw;

    stride &= 0xFFFF;
    if (bits < cb_bits) {
        stride = (int)(uint16_t)((uint32_t)stride << (cb_bits - bits));
        vq_bits = bits;
    }
    idx = quant_vq_nearest(x, cb, dim, 1 << vq_bits, stride);
    bits_write_field(cur, vq_bits, (uint16_t)idx);
    cw = cb + (uint16_t)((uint32_t)idx * (uint32_t)stride);
    if (bits == vq_bits)
        util_copy16((uint16_t *)x, (const uint16_t *)cw, dim);
    else
        quant_scalar_refine_enc(x, cw, step, (int16_t)dim, (int16_t)(bits - vq_bits), cur);
    return idx;
}
