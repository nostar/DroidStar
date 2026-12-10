/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_SCALAR_REFINE_ENC_H
#define CLEAN_QUANT_SCALAR_REFINE_ENC_H

#include <stdint.h>

void quant_scalar_refine_enc(int16_t *x, const int16_t *pred, const int16_t *step,
                             int16_t n, int16_t budget, uint16_t **cur);

#endif
