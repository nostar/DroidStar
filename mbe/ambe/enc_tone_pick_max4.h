/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_PICK_MAX4_H
#define CLEAN_ENC_TONE_PICK_MAX4_H

#include <stdint.h>

int16_t enc_tone_pick_max4(const int32_t *spec, const int16_t off[4], int32_t *max_out);

#endif
