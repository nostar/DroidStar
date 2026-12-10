/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_SCALAR_DEC_BLOCK_H
#define CLEAN_QUANT_SCALAR_DEC_BLOCK_H

#include <stdint.h>

#define QSD_MAX_BITS 12

void quant_scalar_dec_block(int16_t *out, const int16_t *x, const int16_t *pred,
                            int16_t count, int16_t nbits, int16_t scale,
                            const uint16_t **cur);

#endif
