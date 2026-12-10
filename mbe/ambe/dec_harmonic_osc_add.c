/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_harmonic_osc_add.h"
#include "dec_osc_phase_step.h"
#include "fix_cos_interp_mul.h"

int dec_harmonic_osc_add(int32_t *out, int n, int32_t *phase, int16_t inc, const int16_t tab[257],
                         int32_t win, int16_t win_step, int shift)
{
    uint32_t step = (uint32_t)(uint16_t)win_step << 16;
    int k;
    shift = shift > 31 ? 31 : shift < -32 ? -32 : shift;
    for (k = 0; k < n; k++) {
        int64_t v = dec_osc_phase_step(phase, inc, tab), r, sum;
        int32_t lo, a;
        if (v > INT32_MAX || v < INT32_MIN) return 0;
        if (!fix_cos_interp_mul((int32_t)v, win, &r)) return 0;
        lo = (int32_t)(uint32_t)((uint64_t)r & 0xFFFFFFFFu);
        if (shift >= 0) a = (int32_t)((uint32_t)lo << shift);
        else if (shift <= -32) a = lo < 0 ? -1 : 0;
        else a = lo >= 0 ? lo >> -shift : -((-(lo + 1)) >> -shift) - 1;
        win = (int32_t)((uint32_t)win + step);
        sum = (int64_t)out[k] + a;
        out[k] = sum > INT32_MAX ? INT32_MAX : sum < INT32_MIN ? INT32_MIN : (int32_t)sum;
    }
    return 1;
}
