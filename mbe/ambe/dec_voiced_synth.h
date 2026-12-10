/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_VOICED_SYNTH_H
#define CLEAN_DEC_VOICED_SYNTH_H

#include <stdint.h>
#include "dec_params_init.h"
#include "dec_state_init.h"

#define DVS_OFF(f)    ((f) - DS_ZERO_A)
#define DVS_HIST      DVS_OFF(DS_ZERO_A)
#define DVS_HIST_N    DS_ZERO_A_N
#define DVS_PHASE     DVS_OFF(DS_DBL_B4)
#define DVS_POS_M     DVS_OFF(DS_W_B6)
#define DVS_POS_E     DVS_OFF(DS_W_B7)
#define DVS_HPHASE    DVS_OFF(DS_ZERO_B)
#define DVS_BLK_EXP   DVS_OFF(DS_W_F1)
#define DVS_TAB       DVS_OFF(DS_ZERO_C)
#define DVS_WORDS     (DS_ZERO_C + DS_ZERO_C_N - DS_ZERO_A)

#define DVS_MIN_N     1
#define DVS_MAX_N     84
#define DVS_BUF_N     168

struct dec_vs_plan {
    int vprev, vcur;
    int16_t n_m, n_e;
    int16_t r_m, r_e;
    int32_t phase0;
    int32_t phase;
    int16_t sel, diff, halved, doubled;
    int16_t count;
    int16_t start;
};

int dec_voiced_synth_plan(struct dec_vs_plan *p, const uint16_t vs[DVS_WORDS], const uint16_t cur[DP_WORDS],
                          const uint16_t prev[DP_WORDS], int n, int16_t level);

int dec_voiced_synth(int32_t *out, int n, uint16_t vs[DVS_WORDS], const uint16_t cur[DP_WORDS],
                     const uint16_t prev[DP_WORDS], const int16_t *cls, int16_t level);

#endif
