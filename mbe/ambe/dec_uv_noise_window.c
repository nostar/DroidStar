/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_uv_noise_window.h"
#include "util_lcg_rand.h"
#include "util_fill16.h"

static int16_t mulhi2(int16_t a, int16_t b)
{
    return (int16_t)(uint16_t)(((uint32_t)(2 * (int64_t)a * b)) >> 16);
}

void dec_uv_noise_window(int16_t *out, int len, int n, int16_t *hist,
                         const int16_t *win, uint16_t *seed)
{
    int i, p;
    uint16_t x = *seed;
    for (i = 0; i < n; i++) out[i] = mulhi2(hist[i], win[i]);
    if (n <= DEC_UV_HIST - 1) {
        for (i = 0; i < DEC_UV_HIST - n; i++) hist[i] = hist[i + n];
        p = DEC_UV_HIST - n;
    } else
        p = n;
    for (i = 0; i < n; i++) {
        x = util_lcg_rand(x);
        hist[p + i] = (int16_t)x;
    }
    *seed = x;
    for (i = 0; i < n; i++) out[n + i] = mulhi2(hist[i], win[n - i]);
    util_fill16((uint16_t *)&out[2 * n], 0, (int16_t)(uint16_t)((uint16_t)len - (uint16_t)(2 * n)));
}
