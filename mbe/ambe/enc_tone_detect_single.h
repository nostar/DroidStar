/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_DETECT_SINGLE_H
#define CLEAN_ENC_TONE_DETECT_SINGLE_H

#include <stdint.h>

#define ETDS_BINS     126
#define ETDS_FIRST    5
#define ETDS_LAST     122
#define ETDS_NONE     255
#define ETDS_STATE    13

int enc_tone_detect_single_active(int16_t prev);

int16_t enc_tone_detect_single_peak(const int32_t spec[ETDS_BINS]);

int enc_tone_detect_single_smooths(int16_t prev, int16_t idx);

int16_t enc_tone_detect_single(const int32_t spec[ETDS_BINS], int16_t spec_exp, int16_t level_offset,
                               int16_t total_m, int16_t total_exp, int16_t state[ETDS_STATE],
                               int16_t *tone_idx, int16_t level[2]);

#endif
