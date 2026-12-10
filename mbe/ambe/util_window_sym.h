/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_UTIL_WINDOW_SYM_H
#define CLEAN_UTIL_WINDOW_SYM_H

#include <stdint.h>

void util_window_sym(int16_t *out, const int16_t *x, const int16_t *w, int n, int m, int off);

#endif
