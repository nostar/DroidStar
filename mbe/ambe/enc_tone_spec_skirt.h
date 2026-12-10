/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_SPEC_SKIRT_H
#define CLEAN_ENC_TONE_SPEC_SKIRT_H

#include <stdint.h>

enum {
    SKIRT_WORDS = 56,
    SKIRT_FLOOR_MIN = -30719
};

void enc_tone_spec_skirt(int16_t amp[SKIRT_WORDS], int16_t centre, int16_t top, int16_t step);

#endif
