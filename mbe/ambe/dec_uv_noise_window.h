/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_UV_NOISE_WINDOW_H
#define CLEAN_DEC_UV_NOISE_WINDOW_H

#include <stdint.h>

#define DEC_UV_HIST 84

void dec_uv_noise_window(int16_t *out, int len, int n, int16_t *hist,
                         const int16_t *win, uint16_t *seed);

#endif
