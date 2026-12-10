/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_PAIR_SELECT_H
#define CLEAN_ENC_TONE_PAIR_SELECT_H

#include <stdint.h>

#define ETPS_FIRST 9
#define ETPS_BINS  23

int16_t enc_tone_pair_select(const int32_t spec[ETPS_BINS]);

#endif
