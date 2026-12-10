/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_harmonic_band_sum.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t s32(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (u & 0x80000000u) ? (int64_t)u - 0x100000000ll : (int64_t)u;
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)w40(v) >> 16) & 0xFFFFu); }

static int walk(const int16_t *x, uint8_t *used, int16_t f, int16_t sh, int16_t n2, int64_t *sum)
{
    int n = (int16_t)(uint16_t)((uint32_t)(sh - 15) & 0xFFFFu);
    int64_t step, c, half, acc = 0;
    int16_t lim = (int16_t)(n2 >> 1), s, e;
    long win = 0;
    int i;
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    step = (int64_t)f * 65536;
    step = n < 0 ? step >> -n : w40((int64_t)((uint64_t)step << n));
    c = w40(w40(step - (s32(step) >> 2)) + 0x10000);
    half = s32(step) >> 1;
    s = hi16(c);
    do {
        if (++win > 65536) return 1;
        c = w40(c + half);
        e = hi16(c);
        if (e > lim) e = lim;
        if (s < 0 || e <= s) return 1;
        for (i = s; i < e; i++) {
            if (x) acc = w40(acc + x[i]);
            else used[i] = 1;
        }
        c = w40(c + half);
        s = hi16(c);
    } while (s < lim);
    *sum = acc;
    return 0;
}

int pitch_harmonic_band_sum_reads(int16_t f, int16_t sh, int16_t n2, uint8_t used[PHBS_MAX])
{
    int64_t sum;
    int i;
    for (i = 0; i < PHBS_MAX; i++) used[i] = 0;
    return walk(0, used, f, sh, n2, &sum);
}

int pitch_harmonic_band_sum(const int16_t x[PHBS_MAX], int16_t f, int16_t sh, int16_t n2, int64_t *sum)
{
    return walk(x, 0, f, sh, n2, sum);
}
