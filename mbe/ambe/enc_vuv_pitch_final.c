/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vuv_pitch_final.h"
#include "vuv_band_weights.h"

void enc_vuv_pitch_final(int16_t m[VUV_BANDS], int16_t dest[VUV_BANDS], int16_t w[VUV_BANDS],
                         uint32_t *vuv_mask, int16_t *f0,
                         const int16_t a_t[VUV_BANDS], const int16_t b_cur[VUV_BANDS],
                         const int16_t b_lo[VUV_BANDS], const int16_t b_hi[VUV_BANDS],
                         const int16_t x[VUV_BANDS],
                         const int16_t val[PSF_CANDS], const int16_t score[PSF_CANDS],
                         uint16_t mask, int16_t t, int16_t level, int16_t prev)
{
    int16_t lowpass_flag;
    int16_t other = (int16_t)(uint16_t)(1u - (uint16_t)t);

    *vuv_mask = vuv_decide_mask(m, dest, &lowpass_flag, a_t, b_cur, b_lo, b_hi, mask, t, 1, level);
    vuv_band_weights(w, x, 0);
    *f0 = pitch_select_final(val, score, prev, t, other);
}
