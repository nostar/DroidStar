/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_scalar_enc_block.h"
#include "fix_div_subc.h"
#include "bits_write_field.h"
#include "quant_uniform_recon.h"

#define QSE_MAX_BITS 12

void quant_scalar_enc_block(int16_t *x, const int16_t *pred, const int16_t *step,
                            int16_t gain, int n, int16_t bits, uint16_t **cur)
{
    int16_t nb = bits < QSE_MAX_BITS ? bits : QSE_MAX_BITS;

    int16_t nlev = nb >= 0 ? (int16_t)(1 << nb) : 0;
    int16_t extra = (int16_t)(uint16_t)((uint16_t)bits - (uint16_t)nb);
    int i;
    for (i = 0; i < n; i++) {
        int32_t p = (int32_t)(uint32_t)((uint64_t)(2 * (int64_t)step[i] * gain) & 0xFFFFFFFFu);
        int16_t s = (int16_t)(p >> 19);
        int16_t d = (int16_t)(uint16_t)((uint16_t)x[i] - (uint16_t)pred[i]);
        int64_t acc = (int64_t)d * 65536 + (int64_t)s * 32768;
        int16_t a = (int16_t)(uint16_t)(((uint64_t)acc >> 16) & 0xFFFFu);
        int16_t q;
        if (a < 0)
            q = 0;
        else if (a >= s)
            q = (int16_t)(nlev - 1);
        else
            q = (int16_t)fix_div_subc((int32_t)acc, s, nb);
        bits_write_field(cur, nb, (uint16_t)q);
        if (extra > 0)
            bits_write_field(cur, extra, 0);
        x[i] = (int16_t)(uint16_t)((uint16_t)quant_uniform_recon(q, nlev, s, nb) + (uint16_t)pred[i]);
    }
}
