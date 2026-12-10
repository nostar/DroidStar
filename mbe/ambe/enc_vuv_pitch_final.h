/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VUV_PITCH_FINAL_H
#define CLEAN_ENC_VUV_PITCH_FINAL_H

#include <stdint.h>
#include "dec_params_init.h"
#include "vuv_decide_mask.h"
#include "pitch_select_final.h"

enum enc_vuv_pitch_word {
    EVP_B_PTR     = 0x00,
    EVP_A_PTR     = 0x02,
    EVP_VAL_PTR   = 0x04,
    EVP_SCORE_PTR = 0x06,
    EVP_PREV      = 0x08,
    EVP_X_PTR     = 0x10,
    EVP_MASK      = 0x12,
    EVP_LEVEL_HI  = 0x1b,
    EVP_LEVEL_LO  = 0x1c
};

#define EVP_X_OFFSET 16

void enc_vuv_pitch_final(int16_t m[VUV_BANDS], int16_t dest[VUV_BANDS], int16_t w[VUV_BANDS],
                         uint32_t *vuv_mask, int16_t *f0,
                         const int16_t a_t[VUV_BANDS], const int16_t b_cur[VUV_BANDS],
                         const int16_t b_lo[VUV_BANDS], const int16_t b_hi[VUV_BANDS],
                         const int16_t x[VUV_BANDS],
                         const int16_t val[PSF_CANDS], const int16_t score[PSF_CANDS],
                         uint16_t mask, int16_t t, int16_t level, int16_t prev);

#endif
