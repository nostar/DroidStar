/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_harmonic_log_amps.h"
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

static int64_t mul32x16(int32_t v, int16_t c)
{
    int64_t a = w40((int64_t)(uint16_t)((uint32_t)v & 0xFFFFu) * c);
    a = asr(g31(a), 15);
    return w40(a + 2 * (int64_t)(int16_t)((uint32_t)v >> 16) * c);
}

static int lrsb40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned s = (unsigned)(u >> 39) & 1u;
    int n = 0, b;
    for (b = 38; b >= 0 && ((unsigned)(u >> b) & 1u) == s; b--) n++;
    return n;
}

struct phase { int64_t step; int16_t hi; uint16_t lo; };

static void phase_init(struct phase *p, int16_t f0)
{
    int64_t a = w40(2 * 256 * (int64_t)f0);
    int64_t ph;
    p->step = asr(g31(a), 4);
    ph = w40(g31(asr(g31(p->step), 1)) + 32768);
    p->hi = hi16(ph);
    p->lo = (uint16_t)((uint64_t)ph & 0xFFFFu);
}

static void phase_next(struct phase *p)
{
    int64_t ph = w40((int64_t)p->hi * 65536 + p->lo + p->step);
    int16_t h = hi16(ph);
    p->hi = h < SHLA_LAST ? h : SHLA_LAST;
    p->lo = (uint16_t)((uint64_t)ph & 0xFFFFu);
}

int spec_harmonic_log_amps_span(int16_t f0, int count, int *first, int *last)
{
    struct phase p;
    int i;
    if (count <= 0) return 0;
    phase_init(&p, f0);
    *first = p.hi;
    for (i = 0; i < count; i++) phase_next(&p);
    *last = p.hi;
    return 1;
}

void spec_harmonic_log_amps(int16_t *out, const int32_t *spec, int16_t f0, int count, int16_t e0, int16_t off)
{
    struct phase p;
    int16_t lim, k = 1, e;
    int n = 0, i;
    phase_init(&p, f0);
    lim = (int16_t)(uint16_t)(hi16(p.step) + 1);
    for (i = 0; i < 5; i++, k = (int16_t)(k * 2))
        if (k < lim) n++;
    e = (int16_t)(uint16_t)(e0 + n);
    for (i = 0; i < count; i++) {
        int start = p.hi, end, j, nexp;
        uint16_t lo0 = p.lo;
        int64_t sum, mant;
        int16_t ex, m, r = SHLA_FLOOR;
        phase_next(&p);
        end = p.hi;

        sum = w40(spec[start] - mul32x16(spec[start], (int16_t)(lo0 >> 1)));
        sum = asr(g31(sum), n);
        sum = w40(sum + asr(mul32x16(spec[end], (int16_t)(p.lo >> 1)), n));
        for (j = start + 1; (int16_t)(end - start) >= 2 && j < end; j++)
            sum = w40(sum + asr(spec[j], n));
        if (sum == 0) {
            nexp = 0x8000;
            mant = 0;
        } else {
            int le = lrsb40(sum) - 8;
            nexp = -le;
            mant = le >= 0 ? w40((int64_t)((uint64_t)sum << le)) : asr(sum, -le);
        }
        ex = (int16_t)(uint16_t)(e + nexp);
        m = hi16(mant);
        if (ex >= -59 && m != 0)
            r = (int16_t)(uint16_t)(off + fix_log2_q(m, (int16_t)(uint16_t)(ex + 30), 5));
        out[i] = r;
    }
}
