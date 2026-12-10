/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_enh_weight_terms.h"
#include "fix_div_s_signed.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
}
static int64_t asr64(int64_t v, int n)
{
    if (n > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}
static int64_t lo32s(int64_t v) { return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu); }
static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

static int32_t opac(int64_t v)
{
    uint32_t u = (uint32_t)(((uint64_t)v >> 16) & 0x1FFFFu);
    return (u & 0x10000u) ? (int32_t)u - 0x20000 : (int32_t)u;
}

static int64_t sfts32(int64_t v, int n)
{
    v = lo32s(v);
    if (n < -32) n = -32;
    if (n > 31) n = 31;
    return n < 0 ? asr64(v, -n) : w40((int64_t)((uint64_t)v << n));
}
static int lrsb40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    int n = 0, b;
    for (b = 38; b >= 0 && ((u >> b) & 1u) == ((u >> 39) & 1u); b--) n++;
    return n;
}
static int64_t mant40(int64_t v, uint16_t *nexp)
{
    int e;
    if (v == 0) { *nexp = 0x8000; return 0; }
    e = lrsb40(v) - 8;
    *nexp = (uint16_t)(-e);
    return e >= 0 ? w40(v * ((int64_t)1 << e)) : asr64(v, -e);
}

void spec_enh_weight_terms(int16_t a, int16_t ea, int16_t b, int16_t eb, int16_t w0,
                           int16_t *cross_m, int16_t *cross_e, int16_t *sum_m, int16_t *sum_e)
{
    uint16_t t2 = (uint16_t)(((uint16_t)ea << 1) + 1u);
    int64_t acc = asr64(lo32s(w40(2 * (int64_t)a * a)), 1), m;
    int16_t d, sm, den, g, x;
    uint16_t nexp, ar2;

    if (b == 0) {
        d = sm = hi16(acc);
    } else {
        int64_t bb = sfts32(w40(2 * (int64_t)b * b), (int16_t)(uint16_t)(((uint16_t)eb << 1) - t2));
        sm = hi16(w40(acc + bb));
        d = hi16(w40(acc - bb));
        if (d == 0) { *cross_m = 0; *cross_e = 0; *sum_m = 32767; *sum_e = 0; return; }
    }

    acc = 2 * (int64_t)w0 * opac(2 * (int64_t)d * a);
    x = acc == 0 ? 0 : (int16_t)(lrsb40(acc) - 8);
    den = hi16(sfts32(acc, x));
    g = (int16_t)(uint16_t)((uint64_t)fix_div_s_signed(0x3CD013A9, den) & 0xFFFFu);

    m = mant40(2 * (int64_t)g * sm, &nexp);
    *sum_e = (int16_t)nexp;
    ar2 = (uint16_t)((uint16_t)(-t2) - (uint16_t)ea + (uint16_t)x + 4u);
    *sum_m = hi16(m);
    if (*sum_m != 0) *sum_e = (int16_t)(uint16_t)(nexp + ar2 + t2);

    acc = 2 * (int64_t)g * opac(2 * (int64_t)a * b);
    m = mant40(2 * (int64_t)16384 * opac(acc), &nexp);
    *cross_e = (int16_t)nexp;
    *cross_m = hi16(m);
    if (*cross_m != 0) *cross_e = (int16_t)(uint16_t)(nexp + (uint16_t)ea + (uint16_t)eb + ar2 + 2u);
}
