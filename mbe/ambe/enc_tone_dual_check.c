/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_dual_check.h"
#include "fix_bfp_32to16.h"
#include "enc_tone_shape_check.h"

int16_t enc_tone_dual_check(const int32_t *spec, const struct enc_tone_dual_arg tone[2],
                            int16_t spec_exp, int16_t tol, int16_t ref_exp)
{
    int16_t bins[2][7], ex[2];
    int t;
    for (t = 0; t < 2; t++) {
        ex[t] = spec_exp;
        (void)fix_bfp_32to16(bins[t], spec + tone[t].index, 7, &ex[t]);
    }
    for (t = 0; t < 2; t++)
        if (!enc_tone_shape_check(bins[t], ex[t], tone[t].scale, tone[t].pos, tone[t].index, tol, ref_exp))
            return 0;
    return 1;
}
