/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_rdft32.h"

static const int16_t rdft32_cos[32] = {
    32767, 32138, 30274, 27246, 23170, 18205, 12540, 6393,
    0, -6393, -12540, -18205, -23170, -27246, -30274, -32138,
    -32767, -32138, -30274, -27246, -23170, -18205, -12540, -6393,
    0, 6393, 12540, 18205, 23170, 27246, 30274, 32138
};

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

static int16_t hi16(int64_t v)
{
    return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu);
}

void spec_rdft32(int16_t *x)
{
    int16_t h[32];
    int64_t dc = 0;
    int i, k, m;
    h[0] = (int16_t)asr64(x[0], 1);
    for (i = 1; i <= 15; i++) {
        h[i] = (int16_t)asr64((int32_t)x[i] + x[32 - i], 1);
        h[16 + i] = (int16_t)asr64((int32_t)x[i] - x[32 - i], 1);
    }
    h[16] = (int16_t)asr64(x[16], 1);
    for (i = 0; i <= 16; i++) dc += h[i];
    x[0] = (int16_t)(uint16_t)((uint64_t)asr64(dc, 3) & 0xFFFFu);
    x[1] = 0;
    for (k = 1; k <= 15; k++) {
        int64_t re = (int64_t)h[0] * 8192, im = 0;
        for (m = 1; m <= 16; m++) re += asr64((int64_t)h[m] * rdft32_cos[(k * m) & 31], 2);
        for (m = 1; m <= 15; m++) im += asr64((int64_t)h[16 + m] * rdft32_cos[(k * m + 8) & 31], 2);
        x[2 * k] = hi16(re);
        x[2 * k + 1] = hi16(im);
    }
}
