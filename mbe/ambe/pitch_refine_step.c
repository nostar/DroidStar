/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_refine_step.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t s32(int64_t v) { return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu); }

static int64_t asr(int64_t v, int n)
{
    if (v >= 0) return (int64_t)((uint64_t)v >> n);
    return -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

static int64_t sfts(int64_t v, int16_t t)
{
    int n = t > 31 ? 31 : t < -32 ? -32 : t;
    v = s32(v);
    return n < 0 ? asr(v, -n) : w40((int64_t)((uint64_t)v << n));
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

static int64_t mpyf(int16_t x, int64_t ac)
{
    int32_t h = (int32_t)(((uint64_t)ac >> 16) & 0x1FFFFu);
    if (h & 0x10000) h -= 0x20000;
    return w40(2 * (int64_t)x * h);
}

static int16_t add16(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a + (uint16_t)b); }

int16_t pitch_refine_step(int16_t out[4], int16_t k, int16_t f, int16_t fexp, int16_t lim)
{
    int64_t a = (int64_t)k * 65536 + 32768, m = a, p, d, lo, mid, hi;
    int e = 0;
    int16_t sh, e15, centre, lower, upper;

    while (m >= -((int64_t)1 << 30) && m < ((int64_t)1 << 30)) { m *= 2; e++; }
    sh = add16(fexp, (int16_t)-e);
    e15 = (int16_t)(e - 15);
    p = mpyf(f, m);
    centre = hi16(sfts(p, sh));
    out[1] = centre;
    if (!(centre < lim)) return 1;
    d = sfts((int64_t)16384 * 65536, e15);
    lo = w40(m - sfts(d, 1));
    lower = add16(hi16(sfts(mpyf(f, lo), sh)), 1);
    mid = w40(sfts((int64_t)8192 * 65536, e15) + lo);
    hi = w40(d + mid);
    out[0] = lower;
    upper = add16(hi16(sfts(mpyf(f, mid), sh)), 1);
    out[2] = upper;
    out[3] = hi16(sfts(mpyf(f, hi), sh));
    return out[3] < upper ? 1 : 0;
}
