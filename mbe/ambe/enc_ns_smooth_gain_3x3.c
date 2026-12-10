/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_ns_smooth_gain_3x3.h"

static const int16_t smooth_kernel[3][3] = {
    { 0x0b85, 0x0f5c, 0x0b85 },
    { 0x0f5c, 0x147a, 0x0f5c },
    { 0x0b85, 0x0f5c, 0x0b85 },
};

void enc_ns_smooth_gain_3x3(int16_t cur[NSG_CUR], int16_t prev1[NSG_ROW], int16_t prev2[NSG_ROW])
{
    int16_t g[NSG_BINS];
    int i, j;
    cur[32] = cur[31];
    for (i = 0; i < NSG_BINS; i++) {
        int64_t acc = 0;
        for (j = 0; j < 3; j++) {
            acc += 2 * (int64_t)smooth_kernel[0][j] * prev2[i + j];
            acc += 2 * (int64_t)smooth_kernel[1][j] * prev1[i + j];
            acc += 2 * (int64_t)smooth_kernel[2][j] * cur[i + j];
        }
        g[i] = (int16_t)(uint16_t)(((uint64_t)acc >> 16) & 0xFFFFu);
    }
    for (i = 0; i < NSG_BINS; i++) {
        prev2[i] = prev1[i];
        prev1[i] = cur[i];
    }
    cur[0] = g[0];
    for (i = 0; i < NSG_BINS; i++) cur[i + 1] = g[i];
    cur[31] = g[NSG_BINS - 1];
}
