/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_FRAME_H
#define CLEAN_ENC_VAD_FRAME_H

#include <stdint.h>
#include "enc_vad_band_update.h"

enum enc_vad_rec_word {
    VAD_REC_PREV      = 0x00,
    VAD_REC_HIST      = 0x22,
    VAD_REC_NOISE     = 0x24,
    VAD_REC_LEVEL     = 0x25,
    VAD_REC_REF       = 0x26,
    VAD_REC_ADAPT     = 0x28,
    VAD_REC_LVL_M     = 0x29,
    VAD_REC_LVL_E     = 0x39,
    VAD_REC_TRK_M     = 0x49,
    VAD_REC_TRK_E     = 0x59,
    VAD_REC_CNT       = 0x69,
    VAD_REC_PREV_E    = 0x79,
    VAD_REC_SCORE     = 0x7a,
    VAD_REC_METRIC    = 0x7b,
    VAD_REC_PAIR      = 0x81,
    VAD_REC_DIFF0     = 0x99,
    VAD_REC_FRAMES    = 0x9c,
    VAD_REC_AVG       = 0x9d,
    VAD_REC_WORDS     = 0x9e
};
enum { VAD_METRIC_HIST = 6, VAD_PAIR_WORDS = VAD_NBANDS / 2, VAD_PAIR_HIST = 3, VAD_FRAMES_MAX = 8 };

int enc_vad_frame(int16_t rec[VAD_REC_WORDS], const int32_t cur[VAD_NBANDS], int16_t cur_e,
                  int16_t t1, int16_t *hist, uint16_t *cnt_read);

#endif
