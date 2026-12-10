/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_SUBBAND_ANALYSIS_H
#define CLEAN_ENC_SUBBAND_ANALYSIS_H

#include <stdint.h>
#include "enc_subband_mag_frame.h"
#include "enc_tf_peak_track.h"
#include "enc_vad_frame.h"
#include "spec_subband_power_bank.h"

enum {
    ESA_HIST        = 0x000,
    ESA_CHANNELS    = 16,
    ESA_HIST_STRIDE = 49,
    ESA_TF_B        = 0x36e,
    ESA_IN_END      = 383,
    ESA_TF_STATE    = 0x370,
    ESA_NSUB_MIN    = 9
};

int enc_subband_analysis(int16_t rec[ESM_SIZE], int16_t step, int16_t half, const int16_t *win,
                         int32_t acc[SSM_BANDS], int16_t tf[TFPK_WORDS], int16_t vad[VAD_REC_WORDS],
                         int16_t out[SSFP_POWER], int16_t spec[SSPB_SPEC], int32_t tail[SSPB_TAIL],
                         int16_t exps[SSPB_PASSES]);

#endif
