/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_SEGMENT_PERIODICITY_H
#define CLEAN_PITCH_SEGMENT_PERIODICITY_H

#include <stdint.h>

#define PSP_SEGMENTS   8
#define PSP_SEG_WORDS  32
#define PSP_THRESHOLD  6554

enum psp_state {
    PSP_SCORE      = 0,
    PSP_SCORE_HIST = 16,
    PSP_ENERGY     = 40,
    PSP_ENERGY_HIST = 56,
    PSP_ENERGY_EXP = 80,
    PSP_EXP_HIST   = 82,
    PSP_STATE_WORDS = 85
};

int16_t pitch_segment_periodicity(int16_t st[PSP_STATE_WORDS], const int16_t *x, int16_t f,
                                  const int16_t exp_adj[PSP_SEGMENTS]);

int pitch_segment_periodicity_reads(int16_t f, uint8_t used[PSP_SEG_WORDS]);

#endif
