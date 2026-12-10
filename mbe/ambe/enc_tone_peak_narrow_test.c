/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_peak_narrow_test.h"
#include "fix_index_weighted_sum.h"

enum { NARROW_GAIN_Q15 = 27525 };

static int16_t wrap16(int32_t x)
{
    return (int16_t)(uint16_t)(uint32_t)x;
}

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

static uint32_t sh32(uint32_t v, int32_t n)
{
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n >= 0) return v << n;
    if (n == -32) return (int32_t)v < 0 ? 0xFFFFFFFFu : 0;
    return (uint32_t)((int32_t)v >> -n);
}

int16_t enc_tone_peak_narrow_test(const int16_t w[5], int16_t gain, int16_t w_exp, int16_t ref_exp)
{
    int32_t s = fix_index_weighted_sum(w, 5), q = 0;
    int ns, nq, j;
    int16_t ms, mq, es, eq, t1, t2, r;
    uint32_t a, b;
    for (j = 1; j <= 4; j++) q += 2 * j * j * (int32_t)w[j];
    ns = norm32(s);
    nq = norm32(q);
    ms = (int16_t)(uint16_t)(((uint32_t)s << ns) >> 16);
    mq = (int16_t)(uint16_t)(((uint32_t)q << nq) >> 16);
    es = wrap16((int32_t)ref_exp - ns);
    eq = wrap16((int32_t)wrap16((int32_t)ref_exp - nq) + 15);
    t1 = wrap16(2 * ((int32_t)es + 15) - w_exp - eq);
    t2 = wrap16((int32_t)w_exp - eq);
    a = (uint32_t)(2 * (int64_t)gain * mq) - sh32((uint32_t)(2 * (int64_t)ms * ms), t1);
    r = (int16_t)(((int32_t)NARROW_GAIN_Q15 * gain) >> 15);
    b = sh32((uint32_t)(2 * (int32_t)gain * r), t2);
    return (int32_t)a < (int32_t)b ? 1 : 0;
}
