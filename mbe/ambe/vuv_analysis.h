/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_ANALYSIS_H
#define CLEAN_VUV_ANALYSIS_H

#include <stdint.h>

enum vuv_analysis_word {
    VA_PS0      = 0x000,
    VA_PS1      = 0x102,
    VA_PS2      = 0x204,
    VA_PS_WORDS = 0x102,
    VA_SCALE0   = 0x306,
    VA_SCALE1   = 0x307,
    VA_SCALE2   = 0x308,
    VA_PVAL     = 0x311,
    VA_PSCORE   = 0x316,
    VA_BAND_MA  = 0x31b,
    VA_BAND_OUT = 0x323,
    VA_BAND_MB  = 0x32b,
    VA_BAND_WA  = 0x343,
    VA_BAND_E   = 0x34b,
    VA_BAND_WB  = 0x353,
    VA_WA_EXP   = 0x36b,
    VA_RATIO_E  = 0x36c,
    VA_WB_EXP   = 0x36d,
    VA_WORDS    = 0x36e
};

enum vuv_env_word {
    VE_ENV2     = 0x62,
    VE_ENV1     = 0x82,
    VE_ENV0     = 0xa2,
    VE_EXP2     = 0xc2,
    VE_EXP1     = 0xc3,
    VE_EXP0     = 0xc4,
    VE_WORDS    = 0xc5
};

#define VA_NSAMP 145

void vuv_analysis(int16_t st[VA_WORDS], int16_t env[VE_WORDS], const int16_t x[VA_NSAMP], int16_t half);

#endif
