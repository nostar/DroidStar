/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_UV_OVERLAP_ADD_H
#define CLEAN_DEC_UV_OVERLAP_ADD_H

#include <stdint.h>

#define DEC_UV_HIST 84

void dec_uv_overlap_add(int32_t *out, const int16_t *x, int16_t e, int n,
                        int16_t *hist, int16_t *e_prev, const int16_t *win);

#endif
