/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_DETECT_DTMF_H
#define CLEAN_ENC_TONE_DETECT_DTMF_H

#include <stdint.h>

#define ENC_DTMF_BINS 56

int16_t enc_tone_detect_dtmf(const int32_t spec[ENC_DTMF_BINS], int16_t spec_exp, int16_t prev_id,
                             int16_t level_off, int16_t gate, int16_t ref_exp,
                             int16_t *id, int16_t level[2]);

#endif
