/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_SPECTRUM_ENCODE_H
#define CLEAN_QUANT_SPECTRUM_ENCODE_H

#include <stdint.h>
#include "quant_params_init.h"

#define QSE_BITS 31

int16_t quant_spectrum_encode(int16_t *amps, int16_t *pred, int l, int16_t gain, int16_t rho, const uint16_t *q,
                              int shift_on, int ia, int ib, int32_t *dividend, uint16_t **cur);

#endif
