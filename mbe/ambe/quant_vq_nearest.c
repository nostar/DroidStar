/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_vq_nearest.h"

int quant_vq_nearest(const int16_t *x, const int16_t *cb, int dim, int count, int stride)
{
    int64_t best = 0x7FFFFFFF;
    int bi = 0, i, j;
    for (i = 0; i < count; i++) {
        const int16_t *c = cb + (long)i * stride;
        int64_t acc = 0;
        for (j = 0; j < dim; j++) {
            int32_t d = (int32_t)c[j] - x[j];
            if (d > 32767) d = 32767;
            if (d < -32768) d = -32768;
            acc += 2 * (int64_t)d * d;
            if (acc > 0x7FFFFFFF) acc = 0x7FFFFFFF;
        }
        if (acc < best) { best = acc; bi = i; }
    }
    return bi;
}
