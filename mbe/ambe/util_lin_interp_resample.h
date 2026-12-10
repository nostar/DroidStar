/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_UTIL_LIN_INTERP_RESAMPLE_H
#define CLEAN_UTIL_LIN_INTERP_RESAMPLE_H

#include <stdint.h>

void util_lin_interp_resample(int16_t *y, int n, const int16_t *tab, int m);

#endif
