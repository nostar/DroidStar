/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_PAIR_POWER_H
#define CLEAN_ENC_TONE_PAIR_POWER_H

#include <stdint.h>

#define ENC_TONE_PAIR_BINS 7

int16_t enc_tone_pair_power(const int32_t xa[ENC_TONE_PAIR_BINS],
                            const int32_t xb[ENC_TONE_PAIR_BINS],
                            int16_t exp0, int16_t *pa, int16_t *pb);

#endif
