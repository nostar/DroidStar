/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_unvoiced_synth.h"
#include "util_lin_interp_resample.h"
#include "dec_uv_noise_window.h"
#include "dct_rfft_forward.h"
#include "dct_rfft_inverse.h"
#include "dec_uv_spectrum_shape.h"
#include "dec_uv_overlap_add.h"

#define DUS_LOG2N 8
#define DUS_N (1 << DUS_LOG2N)
#define DUS_WIN_PTS 80
#define UV(x) ((x) - DS_SEED)

static const int16_t unvoiced_window[DUS_WIN_PTS + 1] = {
    0x0000,
    0x0e50, 0x143d, 0x18c9, 0x1c9f, 0x2000, 0x230e, 0x25dd, 0x287a,
    0x2aef, 0x2d41, 0x2f77, 0x3193, 0x3399, 0x358c, 0x376d, 0x393e,
    0x3b01, 0x3cb7, 0x3e61, 0x4000, 0x4195, 0x4320, 0x44a2, 0x461c,
    0x478e, 0x48f9, 0x4a5d, 0x4bba, 0x4d11, 0x4e62, 0x4fae, 0x50f4,
    0x5236, 0x5372, 0x54aa, 0x55dd, 0x570d, 0x5838, 0x595f, 0x5a82,
    0x5ba2, 0x5cbf, 0x5dd8, 0x5eed, 0x6000, 0x6110, 0x621c, 0x6326,
    0x642d, 0x6531, 0x6633, 0x6732, 0x682f, 0x692a, 0x6a22, 0x6b18,
    0x6c0b, 0x6cfd, 0x6dec, 0x6eda, 0x6fc5, 0x70af, 0x7197, 0x727d,
    0x7361, 0x7443, 0x7524, 0x7603, 0x76e0, 0x77bc, 0x7896, 0x796e,
    0x7a46, 0x7b1b, 0x7bef, 0x7cc2, 0x7d94, 0x7e64, 0x7f33, 0x7fff
};

int dec_unvoiced_synth(int32_t *out, int n, uint16_t uv[DUS_UV_WORDS], const uint16_t p[DP_WORDS],
                       const int16_t *flags, int16_t level)
{
    int16_t win[DUS_WIN_PTS + 5], buf[DUS_N + 2], e, nuv;
    uint16_t cw;
    int i;
    if (n < DUS_MIN_N || n > DUS_MAX_N) return -1;
    util_lin_interp_resample(win, n, unvoiced_window, DUS_WIN_PTS);
    if ((int16_t)p[DP_MODE] == 3) {
        for (i = 0; i < DS_NOISE_N; i++) uv[UV(DS_NOISE) + i] = 0;
        for (i = 0; i < DUS_N; i++) buf[i] = 0;
        e = 0;
    } else {
        dec_uv_noise_window(buf, DUS_N, n, (int16_t *)&uv[UV(DS_NOISE)], win, &uv[UV(DS_SEED)]);
        cw = (uint16_t)dct_rfft_forward(buf, DUS_LOG2N, 0, 0);
        if (dec_uv_spectrum_shape(buf, DUS_N, p, flags, DUS_N, level, (int16_t)n, &cw, &nuv)) return -1;
        e = dct_rfft_inverse(buf, DUS_LOG2N, 0, (int16_t)cw);
    }
    dec_uv_overlap_add(out, buf, e, n, (int16_t *)&uv[UV(DS_ZERO_D)], (int16_t *)&uv[UV(DS_W_3BB)], win);
    return 0;
}
