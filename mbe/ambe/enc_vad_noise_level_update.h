/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_NOISE_LEVEL_UPDATE_H
#define CLEAN_ENC_VAD_NOISE_LEVEL_UPDATE_H

#include <stdint.h>

int16_t enc_vad_noise_level_update(int16_t level, int16_t energy, int16_t metric);

#endif
