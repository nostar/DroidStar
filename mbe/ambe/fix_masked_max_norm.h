/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_MASKED_MAX_NORM_H
#define CLEAN_FIX_MASKED_MAX_NORM_H

#include <stdint.h>

int32_t fix_masked_max_norm(const int16_t *x, const int16_t *mask, int n, int16_t *nexp);

#endif
