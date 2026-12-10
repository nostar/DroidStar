/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_VUV_CARRY_AMP_LIMIT_H
#define CLEAN_DEC_VUV_CARRY_AMP_LIMIT_H

#include <stdint.h>

enum {
    VC_L = 2,
    VC_MASK = 4,
    VC_STEP = 6,
    VC_AMP = 8,
    VC_SHIFT = 0x42,
    VC_P_WORDS = 0x43
};

enum { VC_H_CUR = 0, VC_H_PREV = 1, VC_H_A = 3, VC_H_B = 5 };

int dec_vuv_carry_reads_hab(int16_t h_cur, int16_t h_prev);

int dec_vuv_carry_threshold(int16_t level, int16_t level_exp, const int16_t *h, int16_t *thr);

int dec_vuv_carry_fill(int16_t *p, const int16_t *q, int16_t thr);

int dec_amp_sum_limit(int16_t *p);

void dec_vuv_carry_amp_limit(int16_t *p, const int16_t *q, const int16_t *h,
                                     int16_t level, int16_t level_exp);

#endif
