/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_VQ_NEAREST_H
#define CLEAN_QUANT_VQ_NEAREST_H

#include <stdint.h>

int quant_vq_nearest(const int16_t *x, const int16_t *cb, int dim, int count, int stride);

#endif
