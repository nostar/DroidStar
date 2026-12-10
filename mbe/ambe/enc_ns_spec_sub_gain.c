/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_ns_spec_sub_gain.h"
#include "tab_ns_gain.h"
#include "fix_div_norm.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t g31(int64_t v)
{
    return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu);
}

static int64_t asr(int64_t v, int n)
{
    return v >= 0 ? v >> n : -((-v - 1) >> n) - 1;
}

static int16_t hi16(int64_t v)
{
    return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu);
}

static int32_t op_ac(int64_t v)
{
    uint32_t u = (uint32_t)(((uint64_t)v >> 16) & 0x1FFFFu);
    return (u & 0x10000u) ? (int32_t)u - 0x20000 : (int32_t)u;
}

static int64_t sfts(int64_t v, int n)
{
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    v = g31(v);
    return n < 0 ? asr(v, -n) : w40((int64_t)((uint64_t)v << n));
}

static int lrsb40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned s = (unsigned)(u >> 39) & 1u;
    int n = 0, b;
    for (b = 38; b >= 0 && ((unsigned)(u >> b) & 1u) == s; b--) n++;
    return n;
}

static int64_t mant(int64_t v, int16_t *nexp)
{
    int e;
    if (v == 0) { *nexp = (int16_t)-32768; return 0; }
    e = lrsb40(v) - 8;
    *nexp = (int16_t)-e;
    return e >= 0 ? w40((int64_t)((uint64_t)v << e)) : asr(v, -e);
}

static int16_t add16(int16_t a, int16_t b)
{
    return (int16_t)(uint16_t)((uint16_t)a + (uint16_t)b);
}

void enc_ns_spec_sub_gain(int16_t g[NSS_BINS], const int16_t x[NSS_BINS], const int16_t n[NSS_BINS],
                          uint32_t mask, int16_t e_x, int16_t e_n)
{
    int64_t m = g31((int64_t)mask);
    int i;
    for (i = 0; i < NSS_BINS; i++) {
        int16_t nv = n[i], en = e_n, ex, k;
        int64_t mx, mn;
        if (i >= 2 && !(i & 1))
            m = asr(g31(m), 2);
        if (!(m & 1)) {

            int64_t w = mant(w40(((int64_t)8192 << 16) + ((int64_t)tab_ns_gain[i] * 32768)), &k);
            int64_t p = w40(2 * (int64_t)nv * op_ac(w));
            en = add16(en, k);
            p = mant(p, &k);
            en = add16(en, k);
            nv = hi16(p);
            en = add16(en, 1);
        }
        mx = mant((int64_t)x[i] * 65536, &k);
        ex = add16(e_x, k);
        mn = mant((int64_t)nv * 65536, &k);
        en = add16(en, k);
        g[i] = 0;
        if (g31(mn) == 0)
            continue;
        if (en < ex && g31(mx) != 0)
            continue;
        if (en == ex && !(g31(mx) < g31(mn)))
            continue;
        {
            int16_t e, q = fix_div_norm((int32_t)mx, hi16(mn), ex, en, &e);
            int64_t v = sfts((int64_t)q * 65536, e);
            v = v - ((int64_t)1 << 31);
            if (v > INT32_MAX) v = INT32_MAX;
            else if (v < INT32_MIN) v = INT32_MIN;
            v = w40(-22118 * (int64_t)op_ac(v));
            g[i] = hi16(sfts(v, 1));
        }
    }
}
