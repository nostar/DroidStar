/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_ns_log_gain.h"
#include "fix_log2_q.h"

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

static int64_t shl_m40off(int64_t v, int n)
{
    return w40((int64_t)((uint64_t)g31(v) << n));
}

static int64_t sat32(int64_t v)
{
    return v > INT32_MAX ? INT32_MAX : v < INT32_MIN ? INT32_MIN : v;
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
    int e = lrsb40(v) - 8;
    *nexp = (int16_t)-e;
    return e >= 0 ? w40((int64_t)((uint64_t)v << e)) : asr(v, -e);
}

static int64_t phase_step(int16_t w)
{
    return asr(g31(w40(64 * (int64_t)w)), 3);
}

void enc_ns_log_gain_index(int16_t *idx, int16_t w, int count)
{
    int64_t p = g31(phase_step(w)), phi = g31(w40(p - 32768));
    int k;
    for (k = 0; k < count; k++) {
        idx[k] = hi16(phi);
        phi = sat32(phi + p);
    }
}

void enc_ns_log_gain(int16_t *out, const int16_t *tab, int16_t w, int count, uint32_t mask)
{
    int64_t p = g31(phase_step(w)), phi = g31(w40(p - 32768));
    int64_t q = asr(g31(shl_m40off(w, 5)), 3), r = q;
    int64_t m = g31((int64_t)mask);
    int k;
    for (k = 0; k < count; k++) {
        int16_t i = hi16(phi), t, e = 0;
        uint16_t frac = (uint16_t)((uint64_t)phi & 0xFFFFu);
        int16_t d = hi16(w40((int64_t)tab[i + 1] * 65536 - (int64_t)tab[i] * 65536));
        int64_t v = w40(w40((int64_t)d * frac) + (int64_t)tab[i] * 65536);
        int n;
        if (g31(v) != 0)
            v = mant(v, &e);
        if (g31(v) == 0)
            t = (int16_t)-32768;
        else
            t = fix_log2_q(hi16(v), (int16_t)(uint16_t)((uint16_t)e + 1u), 4);
        n = (int16_t)(uint16_t)(((uint16_t)hi16(r) << 1) & 0xFFFFu);
        if (n > 31) n = 31;
        if (n >= 0 && ((shl_m40off(1, n) & m) & 0xFFFFFFFF) != 0) {
            if (phi < 0x02b333)
                t = hi16(asr((int64_t)t * 65536, 1));
            else if (phi < 0x05e666) {
                int64_t a = w40(w40(10 * (int64_t)k) + 10);
                a = shl_m40off(a, 16);
                a = w40((int64_t)w * op_ac(a));
                a = shl_m40off(asr(g31(a), 4), 16);
                t = hi16(w40(2 * (int64_t)t * op_ac(a)));
            }
        }
        {
            int32_t o = out[k] + t;
            if (o > 32767) o = 32767;
            if (o < -32768) o = -32768;
            out[k] = (int16_t)(o < NSL_FLOOR ? NSL_FLOOR : o);
        }
        phi = sat32(phi + p);
        r = sat32(q + r);
    }
}
