/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_BAND_MAX_NORM_H
#define CLEAN_FIX_BAND_MAX_NORM_H

#include <stdint.h>

int32_t fix_band_max_norm(const int16_t *x, const int16_t *label, int start, int end,
                          int16_t band, int16_t *nexp);

#endif
