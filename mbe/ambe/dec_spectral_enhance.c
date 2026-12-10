/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_spectral_enhance.h"
#include "spec_enh_rm0_rm1.h"
#include "dec_float_smooth.h"
#include "spec_enh_weight_terms.h"
#include "spec_enh_apply_weights.h"
#include "spec_enh_energy_renorm.h"

int dec_spectral_enhance(int16_t *amp, int n, int16_t *amp_exp, int16_t f0,
                         int16_t *lvl_m, int16_t *lvl_e)
{
    int16_t cosl[DSE_MAX_L];
    int16_t rm0_m, rm0_e, rm1_m, rm1_e, cm, ce, sm, se;
    int32_t mx, e_max;

    if (n < 1 || n > DSE_MAX_L || f0 < 0 || (((int64_t)n * f0 * 64) >> 16) > 511)
        return -1;
    spec_enh_rm0_rm1(amp, n, *amp_exp, f0, &rm0_m, &rm0_e, &rm1_m, &rm1_e, cosl);

    mx = *lvl_e > rm0_e ? *lvl_e : rm0_e;
    if (mx - rm0_e + 4 > 32767 || mx - *lvl_e > 32767)
        return -1;
    dec_float_smooth(lvl_m, lvl_e, rm0_m, rm0_e);

    if (rm0_m <= 0)
        return 0;
    spec_enh_weight_terms(rm0_m, rm0_e, rm1_m, rm1_e, f0, &cm, &ce, &sm, &se);
    e_max = (ce < se ? se : ce) + 1;
    if (e_max > 32767 || e_max - ce > 32768 || e_max - se > 32768)
        return -1;
    if (spec_enh_apply_weights(amp, n, amp_exp, cosl, cm, ce, sm, se))
        return -1;
    if (spec_enh_energy_renorm(amp, n, amp_exp, rm0_m, rm0_e) > 31)
        return -1;
    return 1;
}
