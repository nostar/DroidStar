/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_SPEC_AMPS_STAGE_H
#define CLEAN_ENC_SPEC_AMPS_STAGE_H

#include <stdint.h>
#include "dec_params_init.h"
#include "spec_frame_log_amps.h"
#include "enc_noise_suppress.h"

enum enc_ptab_word {
    EPT_SPEC   = 0x0a,
    EPT_EXP    = 0x0c,
    EPT_NS_MASK = 0x12,
    EPT_NS_ON  = 0x13,
    EPT_NS_LEVEL = 0x14,
    EPT_NS_STATE = 0x16,
    EPT_NS_FN  = 0x18,
    EPT_OFFSET = 0x1a,
    EPT_WORDS  = 0x1d
};
#define ESAS_NS_FN 0x027573u

struct esas_ns {
    int16_t *st;
    int16_t lvl[3];
    uint16_t mask;
};

void enc_spec_amps_stage(uint16_t p[DP_WORDS], int16_t j, const uint16_t *sil, const int32_t spec[SFLA_BINS],
                         int16_t e0, int16_t off, int16_t *level, const struct esas_ns *ns);

#endif
