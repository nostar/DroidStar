/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_DUAL_CHECK_H
#define CLEAN_ENC_TONE_DUAL_CHECK_H

#include <stdint.h>

struct enc_tone_dual_arg {
    int16_t index;
    int16_t scale;
    int16_t pos;
};

int16_t enc_tone_dual_check(const int32_t *spec, const struct enc_tone_dual_arg tone[2],
                            int16_t spec_exp, int16_t tol, int16_t ref_exp);

#endif
