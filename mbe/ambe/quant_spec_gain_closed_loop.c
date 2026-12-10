/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_spec_gain_closed_loop.h"
#include "quant_spectrum_encode.h"
#include "quant_gain_encode.h"
#include "fix_div_s_signed.h"
#include "spec_add_residual_fill56.h"
#include "tab_vq_bits.h"

int quant_spec_gain_closed_loop(int16_t *p, int16_t *gain, const uint16_t *q, int closed, int ia, int ib,
                                uint16_t **cur)
{
    int16_t *amps = p + DP_AMP, pred[DP_NAMP], shift, g, off;
    int l = p[DP_L], bits = tab_vq_bits[0], i;
    uint16_t *reserve = *cur;
    int32_t dividend;
    int64_t q1, q2, d2;

    if (l < 9 || l > DP_NAMP) return -1;
    if (closed && (ia < 0 || ia >= l || ib < 0 || ib >= l)) return -1;
    if (closed) *cur += bits;
    shift = quant_spectrum_encode(amps, pred, l, *gain, QSGC_RHO, q, closed, ia, ib, &dividend, cur);
    if (closed) {
        g = shift;
        (void)quant_gain_encode(&g, (int16_t)l, bits, &reserve);
        *gain = g;
        q1 = fix_div_s_signed(dividend, (int16_t)l);
        d2 = (int64_t)dividend + 2 * (int64_t)g * l;
        if (d2 > INT32_MAX || d2 < INT32_MIN) return -1;
        q2 = fix_div_s_signed((int32_t)d2, (int16_t)l);
        off = (int16_t)(uint16_t)((uint64_t)q2 - (uint64_t)q1);
        for (i = 0; i < l; i++) amps[i] = (int16_t)(uint16_t)((uint16_t)amps[i] + (uint16_t)off);
    }
    spec_add_residual_fill56(amps, pred, l);
    return 0;
}
