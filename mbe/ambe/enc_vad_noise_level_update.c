/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_noise_level_update.h"
#include "fix_add_float.h"

enum {
    W_SLOW_ENERGY = 41944,
    W_SLOW_LEVEL = 64880,
    W_FAST_ENERGY = 52428,
    W_FAST_LEVEL = 58982,
    METRIC_HOLD = 8192,
    METRIC_FAST = 16384,
    ENERGY_FLOOR = -10240
};

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

static int16_t mant16(int32_t p, int *n)
{
    *n = norm32(p);
    return (int16_t)(((uint32_t)p << *n) >> 16);
}

int16_t enc_vad_noise_level_update(int16_t level, int16_t energy, int16_t metric)
{
    int32_t we, wl, k1, v;
    int16_t m1, m2, m, e;
    int n1, n2, k;
    if (metric <= METRIC_HOLD && level >= energy) return level;
    if (metric > METRIC_FAST && energy > ENERGY_FLOOR && level < energy) {
        we = W_FAST_ENERGY; wl = W_FAST_LEVEL; k1 = 4;
    } else {
        we = W_SLOW_ENERGY; wl = W_SLOW_LEVEL; k1 = 1;
    }
    m1 = mant16(energy * we, &n1);
    m2 = mant16(level * wl, &n2);
    m = fix_add_float(m1, (int16_t)(k1 - n1), m2, (int16_t)(7 - n2), &e);
    k = e - 7;
    v = (int32_t)((uint32_t)(uint16_t)m << 16);
    if (k >= 0) v = (int32_t)((uint32_t)v << k);
    else {
        k = -k > 32 ? 32 : -k;
        v = (int32_t)(k == 32 ? (v < 0 ? -1 : 0) : (v >> k));
    }
    return (int16_t)((uint32_t)v >> 16);
}
