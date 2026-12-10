/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_lf_rolloff_quadratic.h"
#include "fix_div_norm.h"

#define MAX32 ((int64_t)0x7FFFFFFFll)
#define MIN32 (-(int64_t)0x80000000ll)

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
}

static int64_t lo32s(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (u & 0x80000000u) ? (int64_t)u - 0x100000000ll : (int64_t)u;
}

static int64_t asr(int64_t v, int n)
{
    return v >= 0 ? v >> n : -((-(v + 1)) >> n) - 1;
}

static int16_t hi16(int64_t v)
{
    return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu);
}

static int exp40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sb = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    if (v == 0) return 0;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sb; b--) n++;
    return n - 8;
}

static int64_t sfts(int64_t v, int16_t t, int satd)
{
    int n = t > 31 ? 31 : t < -32 ? -32 : t;
    v = lo32s(v);
    if (n < 0) return asr(v, -n);
    if (v > MAX32 / ((int64_t)1 << n) || v < -((int64_t)1 << (31 - n))) {
        if (satd) return v > 0 ? MAX32 : MIN32;
    }
    return w40((uint64_t)v << n);
}

static int16_t lim_of(int16_t limit)
{
    return limit < 13108 ? limit : 13107;
}

static int16_t next_f(int16_t f, int16_t f0)
{
    int64_t a = (int64_t)f * 65536 + (int64_t)f0 * 65536;
    return hi16(a > MAX32 ? MAX32 : a < MIN32 ? MIN32 : a);
}

int spec_lf_rolloff_count(int16_t f0, int16_t limit)
{
    int16_t lim = lim_of(limit), f = f0;
    int k = 0;
    if (f >= lim) return 0;
    if (f0 <= 0) return -1;
    do { k++; f = next_f(f, f0); } while (f < lim);
    return k;
}

void spec_lf_rolloff_quadratic(int16_t *amp, int16_t f0, int16_t limit)
{
    int16_t lim = lim_of(limit), f = f0, den, m, e, ac2;
    int64_t a;
    int t2, k = 0;
    a = (int64_t)lim * 65536;
    t2 = exp40(a);
    a = sfts(a, (int16_t)t2, 0);
    den = hi16(a);
    m = fix_div_norm(0x40000000, den, 1, (int16_t)(-4 - t2), &e);
    if (f >= lim) return;
    ac2 = (int16_t)(2 * e);
    do {
        int64_t p = w40((uint64_t)(2 * (int64_t)f * m)), q, r;
        int t1 = exp40(p);
        int16_t t3, sh;
        p = sfts(p, (int16_t)t1, 0);
        t3 = hi16(p);
        sh = (int16_t)(uint16_t)((uint16_t)ac2 - (uint16_t)(2 * t1) - 8u);
        q = w40((uint64_t)(2 * (int64_t)t3 * t3));
        q = lo32s(sfts(q, sh, 0));
        r = w40((uint64_t)(2 * (int64_t)amp[k] * hi16(q)));
        amp[k++] = hi16(r);
        f = next_f(f, f0);
    } while (f < lim);
}
