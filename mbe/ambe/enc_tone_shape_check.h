/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_TONE_SHAPE_CHECK_H
#define CLEAN_ENC_TONE_SHAPE_CHECK_H

#include <stdint.h>

int16_t enc_tone_shape_check(const int16_t bins[7], int16_t bins_exp, int16_t scale,
                             int16_t pos, int16_t offset, int16_t tol, int16_t ref_exp);

#endif
