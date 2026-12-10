/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_QUANT_GAIN_SPECTRUM_H
#define CLEAN_ENC_QUANT_GAIN_SPECTRUM_H

#include <stdint.h>
#include "dec_params_init.h"
#include "quant_params_init.h"

int enc_quant_gain_spectrum(int16_t p[DP_WORDS], uint16_t q[QP_WORDS], int closed, int ia, int ib,
                            uint16_t **cur);

#endif
