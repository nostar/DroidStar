/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_decide_mask.h"
#include "dct_forward.h"
#include "vuv_median3_smooth.h"
#include "vuv_band_weight.h"
#include "vuv_band_soft_value.h"
#include "clean.h"

#define VUV_LEVEL_QUIET   5632
#define VUV_SOFT_HALF     16384
#define VUV_DCT_COEFS     2

static int16_t add16(int a, int b) { return (int16_t)(uint16_t)((unsigned)a + (unsigned)b); }
static int bit(uint16_t mask, int16_t n) { return n >= 0 && n <= 15 && ((mask >> n) & 1u); }

static int cleared(uint16_t mask, int16_t t, int16_t level)
{
    return !bit(mask, add16(t, 2)) && level > VUV_LEVEL_QUIET;
}

static int use_median(uint16_t mask, int16_t t, int16_t u)
{
    return t != 0 && bit(mask, add16(add16(t, -u), 2));
}

int vuv_decide_mask_reads(uint16_t mask, int16_t t, int16_t u, int16_t level)
{
    if (cleared(mask, t, level)) return 0;
    if (use_median(mask, t, u))
        return VUV_RD_ACTIVE | VUV_RD_CUR | VUV_RD_LO
             | (bit(mask, add16(add16(u, t), 2)) ? VUV_RD_HI : 0);
    return VUV_RD_ACTIVE | VUV_RD_CUR
         | (vuv_band_weight_uses_score(mask, u, t) ? VUV_RD_HI : 0);
}

uint32_t vuv_decide_mask(int16_t m[VUV_BANDS], int16_t dest[VUV_BANDS], int16_t *flag,
                         const int16_t a_t[VUV_BANDS], const int16_t b_cur[VUV_BANDS],
                         const int16_t b_lo[VUV_BANDS], const int16_t b_hi[VUV_BANDS],
                         uint16_t mask, int16_t t, int16_t u, int16_t level)
{
    uint32_t out = 0;
    int i;

    if (cleared(mask, t, level)) {
        for (i = 0; i < VUV_BANDS; i++) { m[i] = 0; dest[i] = a_t[i]; }
        *flag = 0;
    } else {
        int16_t c[VUV_BANDS], shift[VUV_BANDS];
        int32_t meas[VUV_BANDS];
        util_copy16((uint16_t *)c, (const uint16_t *)a_t, VUV_BANDS);
        dct_forward(c, VUV_BANDS, VUV_DCT_COEFS);
        *flag = (int16_t)(2 * (int32_t)c[1] < -(int32_t)c[0]);
        for (i = 0; i < VUV_BANDS; i++) shift[i] = (int16_t)(i < VUV_BANDS / 2 ? 0 : *flag);
        if (use_median(mask, t, u))
            vuv_median3_smooth(meas, b_cur, b_lo, b_hi, mask, u, t);
        else
            vuv_band_weight(meas, b_cur, b_hi, mask, u, t);
        vuv_band_soft_value(m, dest, a_t, meas, shift);
    }
    for (i = VUV_BANDS - 1; i >= 0; i--)
        out = (out << 2) | (m[i] > VUV_SOFT_HALF ? 1u : 0u);
    return out;
}
