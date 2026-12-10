/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_level_tracker.h"

enum {
    W07 = 45876, W03 = 19660, W06 = 39322, W098 = 64226, W064 = 41944,
    W08 = 52428, W09 = 58982, W09F = 29491, ACT_SMOOTH = 3277, ACT_FAST = 6554,
    GAIN_MIN = 3277, GAIN_MAX = 31744
};

static int norm40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sb = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sb; b--) n++;
    return n;
}

static int16_t hi16(int64_t v)
{
    return (int16_t)(uint16_t)((uint64_t)v >> 16);
}

static int16_t mant_hi(int64_t v, int16_t *nexp)
{
    int sh;
    if (v == 0) { *nexp = (int16_t)0x8000; return 0; }
    sh = norm40(v) - 8;
    *nexp = (int16_t)-sh;
    return hi16(sh >= 0 ? v * ((int64_t)1 << sh) : v >> -sh);
}

static int64_t sat32(int64_t v)
{
    return v > 0x7FFFFFFF ? 0x7FFFFFFF : v < -(int64_t)0x80000000ll ? -(int64_t)0x80000000ll : v;
}

void enc_level_tracker(int16_t r[TRK_WORDS], int16_t x, int16_t prev, int16_t a, int16_t b)
{
    int16_t smooth = r[TRK_SMOOTH], count, m, e, n, slow, hold, g, gain;
    int64_t d, t, v, w;
    uint32_t dl;
    int32_t absd, sh;
    int near;
    if (a < ACT_SMOOTH) smooth = hi16((int64_t)W07 * r[TRK_SMOOTH] + (int64_t)W03 * x);
    d = ((int64_t)x - prev) * 65536;
    dl = (uint32_t)(uint16_t)((int32_t)x - prev) << 16;
    absd = (int32_t)((int32_t)dl < 0 ? 0u - dl : dl);
    t = ((int64_t)W06 * x) >> 2;
    near = absd < t;
    count = near ? (int16_t)(uint16_t)((uint32_t)(uint16_t)r[TRK_COUNT] + 1u) : 0;
    if (a < ACT_FAST && b < ACT_FAST && near) {
        m = mant_hi(d, &e);
        slow = hi16(((((int64_t)W064 * x) >> 5) + (int64_t)W098 * r[TRK_SLOW]) + 0x8000);
        hold = 32767;
        g = x;
    } else {
        m = mant_hi((int64_t)W08 * r[TRK_M], &n);
        e = (int16_t)(uint16_t)((uint32_t)(uint16_t)r[TRK_E] + (uint16_t)n);
        hold = hi16((int64_t)W09 * r[TRK_HOLD]);
        slow = r[TRK_SLOW];
        g = r[TRK_GAIN];
    }

    v = (int32_t)(uint32_t)(2 * (int64_t)W09 * m);
    sh = e;
    if (sh > 31) sh = 31;
    if (sh < -32) sh = -32;
    v = sh >= 0 ? sat32(v * ((int64_t)1 << sh)) : v >> -sh;
    w = sat32(2 * (int64_t)W09F * g + v);
    w = sat32(w + (((int64_t)W08 * slow) >> 3));
    gain = hi16(w);
    if (gain > GAIN_MAX) gain = GAIN_MAX;
    else if (gain < GAIN_MIN) gain = GAIN_MIN;
    r[TRK_M] = m;
    r[TRK_E] = e;
    r[TRK_SMOOTH] = smooth;
    r[TRK_SLOW] = slow;
    r[TRK_GAIN] = gain;
    r[TRK_HOLD] = hold;
    r[TRK_COUNT] = count;
}
