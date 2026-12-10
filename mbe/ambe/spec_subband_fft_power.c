/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_subband_fft_power.h"
#include "fix_shl_array.h"
#include "spec_window_rfft_power.h"

static const int16_t subband_window[SSFP_N / 2] = {
    0x0a54, 0x0b04, 0x0c63, 0x0e6c, 0x1119, 0x1463, 0x183e, 0x1ca1,
    0x217d, 0x26c4, 0x2c66, 0x3252, 0x3876, 0x3ec1, 0x451f, 0x4b7c,
    0x51c7, 0x57ec, 0x5dd8, 0x637a, 0x68c1, 0x6d9d, 0x71ff, 0x75db,
    0x7924, 0x7bd1, 0x7ddb, 0x7f39, 0x7fea
};

static void build_block(int16_t *frame, const int16_t *hist, const int16_t *newx, int nnew)
{
    int i, nh = SSFP_N - nnew;
    for (i = 0; i < nh; i++) frame[i] = hist[i];
    for (i = 0; i < nnew; i++) frame[nh + i] = newx[i];
}

static void rescale_bands(int16_t *frame, const int16_t *bounds, const int16_t *shifts, int16_t base)
{
    int b;
    for (b = 0; b < SSFP_BANDS; b++) {
        int lo = bounds[b], n = bounds[b + 1] - lo;
        int sh = (int16_t)(uint16_t)((uint16_t)shifts[b] - (uint16_t)base);
        if (n <= 0) continue;
        if (sh > 31) sh = 31;
        if (sh < -32) sh = -32;
        fix_shl_array(frame + lo, frame + lo, n, sh);
    }
}

int16_t spec_subband_fft_power(int16_t frame[SSFP_FRAME], const int16_t *hist, const int16_t *newx, int nnew,
                               const int16_t bounds[SSFP_BANDS + 1], const int16_t shifts[SSFP_BANDS + 1],
                               int16_t base, int32_t *power)
{
    int lo = bounds[SSFP_BANDS];
    build_block(frame, hist, newx, nnew);
    rescale_bands(frame, bounds, shifts, base);
    if (SSFP_N - lo > 0)
        fix_shl_array(frame + lo, frame + lo, SSFP_N - lo,
                      (int16_t)(uint16_t)((uint16_t)shifts[SSFP_BANDS] - (uint16_t)base));
    return spec_window_rfft_power(frame, frame, subband_window, SSFP_N, 6, SSFP_N / 2, 0, base, power);
}
