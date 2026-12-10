/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_scalar_refine_dec.h"
#include "fix_div_subc.h"
#include "quant_scalar_dec_block.h"
#include "tab_refine_steps.h"
#include "clean.h"

static int16_t refine_gain(int16_t idx)
{
    return tab_refine_steps[idx >= 8 ? 7 : idx];
}

void quant_scalar_refine_dec(int16_t *out, const int16_t *pred, const int16_t *step,
                             int16_t n, int16_t budget, const uint16_t **cur)
{
    int16_t q = (int16_t)fix_div_subc((int32_t)budget * 2048, n, 5);
    int16_t head = (int16_t)(uint16_t)((uint16_t)budget - (uint16_t)((int32_t)q * n));
    int16_t rest = (int16_t)(uint16_t)((uint16_t)n - (uint16_t)head);
    int16_t lo = (int16_t)(uint16_t)((uint16_t)q - 1u);

    if (head > 0)
        quant_scalar_dec_block(out, step, pred, head,
                               (int16_t)(uint16_t)((uint16_t)q + 1u), refine_gain(q), cur);
    if (lo < 0) {
        if (rest > 0)
            util_copy16((uint16_t *)(out + head), (const uint16_t *)(pred + head), rest);
    } else {
        quant_scalar_dec_block(out + head, step + head, pred + head, rest, q, refine_gain(lo), cur);
    }
}
