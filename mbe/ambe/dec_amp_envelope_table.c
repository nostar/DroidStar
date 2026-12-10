/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_amp_envelope_table.h"
#include "fix_add_float.h"
#include "fix_sqrt_norm.h"
#include "fix_div_norm.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
}
static int64_t asr64(int64_t v, int n)
{
    if (n <= 0) return v;
    if (n > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}
static int64_t lo32s(int64_t v) { return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu); }
static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }
static int16_t wrap16(int32_t v) { return (int16_t)(uint16_t)((uint32_t)v & 0xFFFFu); }

static int32_t op17(int64_t v)
{
    uint32_t u = (uint32_t)(((uint64_t)v >> 16) & 0x1FFFFu);
    return (u & 0x10000u) ? (int32_t)u - 0x20000 : (int32_t)u;
}

static int exp40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    int n = 0, b;
    if (v == 0) return 0;
    for (b = 38; b >= 0 && ((u >> b) & 1u) == ((u >> 39) & 1u); b--) n++;
    return n - 8;
}

static int16_t mant(int64_t *v)
{
    int e;
    if (lo32s(*v) == 0) return 0;
    e = exp40(*v);
    *v = e >= 0 ? w40((int64_t)((uint64_t)*v << e)) : asr64(*v, -e);
    return wrap16(-e);
}

static int64_t sfts32(int64_t v, int16_t t)
{
    int n = t < -32 ? -32 : t > 31 ? 31 : t;
    v = lo32s(v);
    return n < 0 ? asr64(v, -n) : w40((int64_t)((uint64_t)v << n));
}

static int add_float(int16_t m1, int16_t e1, int16_t m2, int16_t e2, int16_t *m, int16_t *e)
{
    int32_t d = (int32_t)e2 - e1, wd = wrap16(d), nwd = wrap16(-wd);
    if (m1 != 0 && m2 != 0 && wd < 32 && nwd < 32
        && (d >= 32 || d <= -32 || e1 == 32767 || e2 == 32767))
        return -1;
    *m = fix_add_float(m1, e1, m2, e2, e);
    return 0;
}

int dec_amp_envelope_table(int32_t c, int16_t a0, int16_t a1, int16_t b, int n,
                                   int16_t *mant_out, int16_t *expo_out)
{
    int64_t v;
    int16_t n1, n0, n2, n3, nb, p, q, bm, ep, eq, eb;
    int k;

    v = 2 * (int64_t)a0 * a0;
    n1 = mant(&v);
    {
        int64_t bb = 2 * (int64_t)b * b;
        n0 = mant(&bb);
        v = 2 * (int64_t)hi16(v) * op17(bb);
    }
    n2 = mant(&v);
    p = hi16(v);
    ep = wrap16(-8 + n1 + n0 + n2 + 30);
    v = 2 * (int64_t)b * a0;
    n3 = mant(&v);
    q = hi16(v);
    eq = wrap16(11 + n3);

    v = (int64_t)b * 65536;
    nb = mant(&v);
    bm = hi16(v);
    eb = wrap16(nb + 15);

    for (k = 1; k <= n; k++) {
        int16_t nd, ne, ed, ex, r, s, sum, esum, root_m, eroot, den, eden, quo, equo;
        int64_t root;
        int32_t x;

        v = (int64_t)(int32_t)(uint32_t)((uint32_t)k << 16) - c;
        nd = mant(&v);
        v = 2 * (int64_t)b * op17(v);
        ne = mant(&v);
        r = hi16(v);
        ed = wrap16(31 + nd + ne);

        v = 2 * (int64_t)a1 * r;
        ex = (int16_t)exp40(v);
        v = sfts32(v, ex);
        s = hi16(v);
        if (add_float(p, ep, s, wrap16(ed - ex - 4), &sum, &esum)) return -1;

        x = (int32_t)sum * 65536;
        eroot = esum;
        {
            int16_t dummy = 0;
            root = fix_sqrt_norm(x, x != 0 ? &eroot : &dummy);
        }
        eroot = wrap16(eroot + mant(&root));
        root_m = hi16(root);
        if (add_float(q, eq, root_m, eroot, &den, &eden)) return -1;

        quo = fix_div_norm((int32_t)r * 65536, den, ed, eden, &equo);
        v = w40(sfts32((int64_t)quo * 65536, wrap16(equo - 15)) - (int64_t)b * 65536);
        if (lo32s(v) >= 0) {
            mant_out[k - 1] = bm;
            expo_out[k - 1] = eb;
        } else {
            mant_out[k - 1] = quo;
            expo_out[k - 1] = equo;
        }
    }
    return 0;
}
