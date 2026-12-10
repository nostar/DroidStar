/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_ANALYZE_HALF_H
#define CLEAN_ENC_ANALYZE_HALF_H

#include <stdint.h>
#include "enc_state_init.h"
#include "enc_tone_detect.h"

#define EAH2_HPF_STATE  0x000
#define EAH2_HIST_WORDS 383
#define EAH2_SAVE_WORDS 258
#define EAH2_SCALE      0x312

struct enc_analyze_half_probe {
    int32_t spec[ETD_BINS];
    int16_t spec_exp;
};

int enc_analyze_half(int16_t st[ENC_ST_WORDS], const int16_t *x, int n, int half, uint16_t cmode,
                     struct enc_analyze_half_probe *probe);

#endif
