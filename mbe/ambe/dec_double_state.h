/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_DOUBLE_STATE_H
#define CLEAN_DEC_DOUBLE_STATE_H

#include <stdint.h>

int dec_double_state(int32_t *hist, int32_t *acc, int16_t v, int16_t *w3, int16_t *w2,
                             int32_t *out, int16_t *q_mant, int16_t *q_exp);

#endif
