/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_ANALYSIS_H
#define CLEAN_PITCH_ANALYSIS_H

#include <stdint.h>
#include "pitch_track.h"
#include "pitch_segment_periodicity.h"

#define PA_N          255
#define PA_LOG2N      8
#define PA_SCALE      (-7)
#define PA_BINS       128
#define PA_LEVEL_HI   8192

enum pa_state {
    PA_TRK      = 0x30A,
    PA_HIST     = 0x311,
    PA_PSP      = 0x31B,
    PA_MASK     = 0x3AD,
    PA_MASK1    = 0x3AE,
    PA_MASK2    = 0x3AF,
    PA_ST_WORDS = 0x3B0
};

enum pa_level {
    PA_LV_BITS  = 0x22,
    PA_LV_LEVEL = 0x24,
    PA_LV_M     = 0x29,
    PA_LV_E     = 0x39,
    PA_LV_7D    = 0x7D,
    PA_LV_USED  = 0x91,
    PA_LV_9D    = 0x9D,
    PA_LV_WORDS = 0x9E
};

enum {
    PA_OK = 0,
    PA_NEED_RANGE = PT_NEED_RANGE,
    PA_NEED_MARKS = PT_NEED_MARKS,
    PA_NEED_BANDS = 3,
    PA_NEED_LEVEL = 4,
    PA_BAD = -1
};

struct pitch_analysis_in {
    const int16_t *x;
    struct pitch_track_in pt;
    const int16_t *bands;
    int bands_loaded;
    uint8_t bused[PSP_SEG_WORDS];
    const int16_t *exp_adj;
    const int16_t *lv;
    const uint8_t *lvvalid;
    uint8_t lvneed[PA_LV_WORDS];
};

int pitch_analysis(int16_t st[PA_ST_WORDS], int32_t power[PA_BINS], int16_t *scale,
                   struct pitch_analysis_in *in);

#endif
