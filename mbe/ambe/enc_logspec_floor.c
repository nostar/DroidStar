/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_logspec_floor.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t asr(int64_t v, int n)
{
    return v >= 0 ? v >> n : -((-v - 1) >> n) - 1;
}

static int16_t hi16(int64_t v)
{
    return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu);
}

void enc_logspec_floor(int16_t *x, int16_t *avg, int16_t t)
{
    int16_t v = *avg;
    int64_t a;
    if (t <= 13107) {
        int k = t > 6554 ? 0 : t > 4369 ? 1 : 2, j;
        int64_t drop = -15360 * (int64_t)t;
        for (j = k; j >= 0; j--) {
            int64_t f = (int64_t)x[j + 1] * 65536 + drop;
            int16_t cand;
            if (f > INT32_MAX) f = INT32_MAX;
            else if (f < INT32_MIN) f = INT32_MIN;
            cand = hi16(f);
            if (x[j] < cand) x[j] = cand;
        }
    }
    a = w40((int64_t)t * 52428);
    a = asr((int64_t)(int32_t)(uint32_t)((uint64_t)a & 0xFFFFFFFFu), 3);
    a = w40(a + (int64_t)58982 * v);
    *avg = hi16(a);
}
