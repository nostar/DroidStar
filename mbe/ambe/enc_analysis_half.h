/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_ANALYSIS_HALF_H
#define CLEAN_ENC_ANALYSIS_HALF_H

#include <stdint.h>
#include "enc_subband_analysis.h"
#include "pitch_analysis.h"

enum {
    EAH_SPEC   = 0x006,
    EAH_AVG    = 0x106,
    EAH_EXPS   = 0x126,
    EAH_FRAME  = 0x133
};

#define EAH_ST_WORDS PA_ST_WORDS

int enc_analysis_half(int16_t rec[ESM_SIZE], int16_t st[EAH_ST_WORDS], int16_t vad[VAD_REC_WORDS],
                      const int16_t in[ESA_IN_END], int16_t step, int16_t half, int32_t power[PA_BINS],
                      int16_t *scale);

#endif
