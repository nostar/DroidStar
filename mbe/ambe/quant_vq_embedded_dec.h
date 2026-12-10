/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_VQ_EMBEDDED_DEC_H
#define CLEAN_QUANT_VQ_EMBEDDED_DEC_H

#include <stdint.h>

int quant_vq_embedded_dec(int16_t *out, int dim, const int16_t *cb, int stride, int cb_bits, int bits,
                          const int16_t *step, const uint16_t **cur);

#endif
