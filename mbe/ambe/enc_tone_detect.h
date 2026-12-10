/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_DETECT_H
#define CLEAN_ENC_TONE_DETECT_H

#include <stdint.h>

#define ETD_BINS   128
#define ETD_NONE   255
#define ETD_STATE  13

int16_t enc_tone_detect(const int32_t spec[ETD_BINS], int16_t spec_exp, int16_t level_offset,
                        int16_t state[ETD_STATE], int16_t level[2]);

int enc_tone_detect_silent(const int32_t spec[ETD_BINS], int16_t spec_exp);

int enc_tone_detect_reads_levels(const int32_t spec[ETD_BINS], int16_t spec_exp, int16_t level_offset,
                                 int16_t prev);

#endif
