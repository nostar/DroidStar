/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_PARAMS_INIT_H
#define CLEAN_ENC_TONE_PARAMS_INIT_H

#include <stdint.h>

enum enc_tone_param_word { ENC_TONE_AMP = 0x0a57, ENC_TONE_ID = 0x0a58 };

int16_t enc_tone_params_init(int16_t id, int16_t level, int16_t *tone_id, int16_t *tone_amp);

#endif
