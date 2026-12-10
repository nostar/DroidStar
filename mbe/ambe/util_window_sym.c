/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_window_sym.h"
#include "util_fill16.h"

static int16_t mpyr_hi(int16_t a, int16_t b, int satd)
{
    int64_t v = 2 * (int64_t)a * b + 0x8000;
    if (v > 0x7FFFFFFFll && satd) v = 0x7FFFFFFFll;
    return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu);
}

void util_window_sym(int16_t *out, const int16_t *x, const int16_t *w, int n, int m, int off)
{
    int h = n >> 1, odd = n & 1, j;
    int16_t *c = off != 0 ? out + off : out;
    int16_t *back = off != 0 ? c - 1 : out + m - 1;
    if (odd) *c++ = mpyr_hi(w[h], x[h], 0);
    for (j = 0; j < h; j++) {
        c[j] = mpyr_hi(x[h + odd + j], w[h - 1 - j], 1);
        back[-j] = mpyr_hi(x[h - 1 - j], w[h - 1 - j], 1);
    }
    util_fill16((uint16_t *)(c + h), 0, m - n);
}
