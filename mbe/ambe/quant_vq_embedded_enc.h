/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_VQ_EMBEDDED_ENC_H
#define CLEAN_QUANT_VQ_EMBEDDED_ENC_H

#include <stdint.h>

int quant_vq_embedded_enc(int16_t *x, int dim, const int16_t *cb, int stride, int cb_bits, int bits,
                          const int16_t *step, uint16_t **cur);

#endif
