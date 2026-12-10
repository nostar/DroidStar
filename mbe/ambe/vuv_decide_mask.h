/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_DECIDE_MASK_H
#define CLEAN_VUV_DECIDE_MASK_H

#include <stdint.h>

#define VUV_BANDS 8

enum {
    VUV_RD_ACTIVE = 1,
    VUV_RD_CUR = 2,
    VUV_RD_LO = 4,
    VUV_RD_HI = 8
};
int vuv_decide_mask_reads(uint16_t mask, int16_t t, int16_t u, int16_t level);

uint32_t vuv_decide_mask(int16_t m[VUV_BANDS], int16_t dest[VUV_BANDS], int16_t *flag,
                         const int16_t a_t[VUV_BANDS], const int16_t b_cur[VUV_BANDS],
                         const int16_t b_lo[VUV_BANDS], const int16_t b_hi[VUV_BANDS],
                         uint16_t mask, int16_t t, int16_t u, int16_t level);

#endif
