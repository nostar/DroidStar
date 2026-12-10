/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dct_rfft_split.h"
#include "dct_rfft_split_butterfly_a.h"
#include "dct_rfft_split_butterfly_b.h"
#include "util_fft_radix2_stage.h"

static int32_t asr32(int32_t v, int k)
{
    return v >= 0 ? v >> k : -((-(v + 1)) >> k) - 1;
}

static int16_t hi16(int32_t v)
{
    return (int16_t)(uint16_t)(((uint32_t)v >> 16) & 0xFFFFu);
}

int16_t dct_rfft_split(int16_t *x, int log2n, int inverse, int nyq_sep, int16_t scale)
{
    int n = 1 << log2n, q = n / 4 - 1, step = 512 >> log2n;
    int32_t x0 = x[0], x1 = x[1], v;
    int16_t *a = x + 2, *b = x + n / 2 + 2, *mid = x + n / 2;

    if (nyq_sep == 0) {
        x[0] = hi16((x0 + x1) * 32768);
        x[1] = hi16((x0 - x1) * 32768);
    } else if (inverse == 0) {
        x[n] = hi16((x0 - x1) * 32768);
        x[0] = hi16((x0 + x1) * 32768);
        x[n + 1] = 0;
        x[1] = 0;
    } else {
        int32_t xn = x[n];
        x[0] = hi16(asr32((x0 + xn) * 32768, 1));
        x[1] = hi16(asr32((x0 - xn) * 32768, 1));
    }
    if (inverse) dct_rfft_split_butterfly_a(a, b, q);
    else dct_rfft_split_butterfly_b(a, b, q);
    util_fft_radix2_stage(a, b, q, step, -1);

    mid[0] = hi16(asr32((int32_t)mid[0] * 65536, 1));
    v = (int32_t)(0u - (uint32_t)((int32_t)mid[1] * 65536));
    mid[1] = hi16(asr32(v, 1));
    return (int16_t)(uint16_t)((uint32_t)(uint16_t)scale + 1u);
}
