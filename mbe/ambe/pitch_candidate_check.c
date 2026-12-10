/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_candidate_check.h"
#include "pitch_harmonic_band_sum.h"
#include "pitch_window_residual_ratio.h"

#define MAX32 ((int64_t)0x7FFFFFFF)
#define MIN32 (-(int64_t)0x80000000)

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}
static uint64_t u40(int64_t v) { return (uint64_t)v & 0xFFFFFFFFFFull; }
static int64_t s32(int64_t v)
{
    uint32_t lo = (uint32_t)(u40(v) & 0xFFFFFFFFu);
    return (lo & 0x80000000u) ? (int64_t)lo - ((int64_t)1 << 32) : (int64_t)lo;
}
static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)((u40(v) >> 16) & 0xFFFFu); }
static int64_t asr(int64_t v, int n)
{
    if (n > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

static int64_t fin(int64_t exact, int satd)
{
    if (satd && exact > MAX32) return MAX32;
    if (satd && exact < MIN32) return MIN32;
    return w40((uint64_t)exact);
}

static int64_t sfts(int64_t v, int n, int satd)
{
    v = s32(v);
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n < 0) return asr(v, -n);
    if (v > (MAX32 >> n) || v < -((int64_t)1 << (31 - n)))
        if (satd) return v > 0 ? MAX32 : MIN32;
    return w40((uint64_t)v << n);
}
static int16_t expo(int64_t v)
{
    uint64_t u = u40(v);
    unsigned sg = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    if (v == 0) return 0;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sg; b--) n++;
    return (int16_t)(n - 8);
}
static int32_t op_ac(int64_t v)
{
    uint32_t u = (uint32_t)((u40(v) >> 16) & 0x1FFFFu);
    return (u & 0x10000u) ? (int32_t)u - 0x20000 : (int32_t)u;
}
static int64_t mpy(int32_t x, int32_t y, int frct, int satd) { return fin((int64_t)x * y * (frct ? 2 : 1), satd); }
static int64_t mas(int64_t acc, int32_t x, int32_t y, int frct, int satd) { return fin(acc - (int64_t)x * y * (frct ? 2 : 1), satd); }
static int64_t sub(int64_t a, int64_t b, int satd) { return fin(a - b, satd); }
static int64_t absv(int64_t v, int satd) { return fin(((u40(v) >> 31) & 1u) ? -v : v, satd); }
static int64_t hiw(int16_t x) { return (int64_t)x * 65536; }
static int64_t kuns(uint16_t k) { return (int64_t)((uint32_t)k << 16); }
static int ge(int64_t a, int64_t b) { return s32(a) >= s32(b); }
static int16_t w16(int32_t v) { return (int16_t)(uint16_t)((uint32_t)v & 0xFFFFu); }
static int16_t neg16(int16_t x) { return x == -32768 ? x : (int16_t)-x; }

static int half_closer(int16_t p, int16_t r, int satd)
{
    int64_t full = absv(sub(hiw(p), hiw(r), satd), satd);
    int64_t half = absv(sub(sfts(hiw(p), -1, satd), hiw(r), satd), satd);
    return !ge(half, full);
}

static int mark(uint8_t *u, const uint8_t *src, int n)
{
    int i, nw = 0;
    for (i = 0; i < n; i++)
        if (src[i] && !u[i]) { u[i] = 1; nw = 1; }
    return nw;
}

static int band_sum(const int16_t *x, uint8_t *xu, int16_t p, int16_t sh, int64_t *sum)
{
    uint8_t u[PHBS_MAX];
    if (pitch_harmonic_band_sum_reads(p, sh, 2 * PCC_WIN, u)) return PCC_BAD;
    if (mark(xu, u, PCC_WIN)) return PCC_NEED;
    return pitch_harmonic_band_sum(x, p, sh, 2 * PCC_WIN, sum) ? PCC_BAD : 0;
}

static int resid(const int16_t *x, uint8_t *xu, int16_t m, int16_t e, int16_t p, int16_t sh, int16_t *r)
{
    uint8_t u[PCC_WIN] = { 0 };
    int16_t k = pitch_window_residual_ratio_start(p, sh), n = w16(32 - (int32_t)k);
    int i;
    if (n > 0 && k < 0) return PCC_BAD;
    if (n > 0) for (i = k; i < PCC_WIN; i++) u[i] = 1;
    if (mark(xu, u, PCC_WIN)) return PCC_NEED;
    *r = pitch_window_residual_ratio(x, m, e, p, sh);
    return 0;
}

#define NEED_STK(i) do { if (!wu[i]) { wu[i] = 1; return PCC_NEED; } } while (0)

int pitch_candidate_check(const int16_t x[PCC_WIN], const int32_t spec[PCWE_BINS], const struct pcc_args *a,
                          uint8_t xu[PCC_WIN], uint8_t su[PCWE_BINS], uint8_t wu[PCC_NSTK], int16_t *out, int16_t *ret)
{
    const int16_t p = a->p;
    int16_t r5, m1, m2, e1, e2, ar3, t3, t, k;
    int64_t sum, ac0, ac1, ac3;
    int bad, rc;

    if (p >= 13107) {
        rc = pitch_spectral_check_reads(spec, p, -4, su);
        if (rc) return rc < 0 ? PCC_BAD : PCC_NEED;
        r5 = pitch_spectral_check(spec, p, -4, &bad);
        if (bad) return PCC_BAD;
        if (r5 >= 0) goto keep;
    }

    if ((rc = band_sum(x, xu, p, 5, &sum)) != 0) return rc;
    e1 = expo(sum);
    ac0 = sfts(sum, e1, 0);
    m1 = hi16(ac0);
    t3 = e1;
    if ((rc = resid(x, xu, m1, neg16(e1), p, 5, &r5)) != 0) return rc;
    if (6554 >= p) goto keep;

    if ((rc = band_sum(x, xu, p, 4, &sum)) != 0) return rc;
    e2 = expo(sum);
    ar3 = neg16(e2);
    m2 = hi16(sfts(sum, e2, 0));
    if (w16((int32_t)neg16(e1) + 1) < ar3) goto weigh;

    t3 = w16((int32_t)w16((int32_t)t3 - e2) - 1);
    ac0 = sfts(mpy(m2, op_ac(kuns(35424)), 0, 1), t3, 0);
    ac1 = sfts(hiw(m1), -1, 0);
    if (ge(ac1, ac0)) goto weigh;

    if (a->count >= 3) {
        NEED_STK(PCC_REF3);

        if (hi16(mas(hiw(p), a->stk[PCC_REF3], op_ac(kuns(58982)), 0, 0)) >= 0
            && hi16(sub(mpy(p, op_ac(kuns(59578)), 0, 0), hiw(a->stk[PCC_REF3]), 0)) <= 0)
            goto weigh;
    }

    NEED_STK(PCC_REF1);
    if (hi16(mas(hiw(p), a->stk[PCC_REF1], op_ac(kuns(55706)), 0, 0)) < 0) goto halve;
    if (hi16(sub(mpy(p, op_ac(kuns(57000)), 0, 0), hiw(a->stk[PCC_REF1]), 0)) > 0) goto halve;

weigh:

    ac0 = sfts(hiw(m1), -1, 0);
    t3 = w16((int32_t)w16((int32_t)ar3 - neg16(e1)) - 1);
    ac1 = sfts(mpy(m2, op_ac(kuns(59578)), 0, 1), t3, 1);
    ac3 = ac0;
    if (ge(ac3, ac1)) goto recheck;
    NEED_STK(PCC_SCORE);
    if (!(a->stk[PCC_SCORE] < r5) && a->stk[PCC_SCORE] >= 6554) goto by_ratio;
    NEED_STK(PCC_FLAG);
    if (a->stk[PCC_FLAG] != 0) {
        NEED_STK(PCC_REF2);
        if (half_closer(p, a->stk[PCC_REF2], 1)) goto halve;
        goto recheck;
    }
by_ratio:
    if (a->ratio < 3277) {
        ac1 = sfts(mpy(m2, op_ac(kuns(46812)), 0, 1), t3, 1);
        if (ge(ac0, ac1)) goto recheck;
        goto halve;
    }

    ac0 = mas(kuns(22938), 9830, a->ratio, 0, 0);
    ac0 = mpy(m1, op_ac(ac0), 1, 0);
    ac1 = sfts(hiw(m2), t3, 1);
    if (ge(ac0, ac1)) goto recheck;
    if (half_closer(p, a->prev, 1)) goto halve;
    /* fall through: |p/2 - prev| >= |p - prev| */
recheck:
    if (a->count < 3) goto keep;
    if (!ge(sfts(hiw(m2), t3, 1), ac3)) goto keep;
    NEED_STK(PCC_REF2);
    if (!half_closer(p, a->stk[PCC_REF2], 1)) goto keep;

halve:
    if ((rc = resid(x, xu, m2, ar3, p, 4, &k)) != 0) return rc;
    t = hi16(fin((int64_t)(u40(fin(sfts(hiw(p), -1, 0) + 0x8000, 0)) & ~(uint64_t)0xFFFFu), 0));
    *out = k;
    *ret = t;
    return 0;

keep:
    *out = r5;
    *ret = p;
    return 0;
}
