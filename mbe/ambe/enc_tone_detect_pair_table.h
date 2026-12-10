/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_DETECT_PAIR_TABLE_H
#define CLEAN_ENC_TONE_DETECT_PAIR_TABLE_H

#include <stdint.h>

#define ETDP_BINS     24
#define ETDP_ID_BASE  160
#define ETDP_STATE    13

int enc_tone_detect_pair_table_selects(int16_t prev);

int16_t enc_tone_detect_pair_table_index(int16_t prev, const int32_t spec[ETDP_BINS]);

void enc_tone_detect_pair_table_bins(int16_t k, int16_t *lo, int16_t *hi);

int enc_tone_detect_pair_table_balanced(const int32_t spec[ETDP_BINS], int16_t spec_exp, int16_t lo, int16_t hi);

int16_t enc_tone_detect_pair_table(const int32_t spec[ETDP_BINS], int16_t spec_exp, int16_t level_offset,
                                   int16_t total_m, int16_t total_exp, int16_t state[ETDP_STATE],
                                   int16_t *tone_idx, int16_t level[2]);

#endif
