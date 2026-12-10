/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_SCALAR_ENC_BLOCK_H
#define CLEAN_QUANT_SCALAR_ENC_BLOCK_H

#include <stdint.h>

void quant_scalar_enc_block(int16_t *x, const int16_t *pred, const int16_t *step,
                            int16_t gain, int n, int16_t bits, uint16_t **cur);

#endif
