/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_UV_BAND_INV_RMS_H
#define CLEAN_DEC_UV_BAND_INV_RMS_H

#include <stdint.h>

void dec_uv_band_inv_rms(const int16_t *x, int n, int16_t *mant, int16_t *exp);

#endif
