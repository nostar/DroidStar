/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_vuv_carry_amp_limit.h"
#include "fix_log2_q.h"
#include "fix_div_s_signed.h"
#include "fix_pow2_q.h"
#include "util_sum16.h"
#include "fix_div_norm.h"
#include "fix_mult_array.h"

#define AMP_SUM_MAX 320

static int64_t sfts(int64_t v, int16_t t)
{
    int n = t > 31 ? 31 : t < -32 ? -32 : t;
    return n < 0 ? (v >= 0 ? v >> -n : -((-(v + 1)) >> -n) - 1) : v * ((int64_t)1 << n);
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }
static uint32_t lo32(int64_t v) { return (uint32_t)((uint64_t)v & 0xFFFFFFFFu); }
static int32_t sext16(uint32_t v) { return (int16_t)(uint16_t)(v & 0xFFFFu); }

static int norm32(int32_t x)
{
    uint32_t u = (uint32_t)x, sg = u >> 31;
    int k = 0;
    while (k < 31 && ((u >> (30 - k)) & 1u) == sg) k++;
    return k;
}

int dec_vuv_carry_reads_hab(int16_t h_cur, int16_t h_prev)
{
    return h_prev >= h_cur || h_prev >= hi16((int32_t)h_cur * 40960);
}

int dec_vuv_carry_threshold(int16_t level, int16_t level_exp, const int16_t *h, int16_t *thr)
{
    int16_t g, r, a3;
    int32_t t, d;
    if (level == 0) return 0;
    a3 = (int16_t)(uint16_t)(3 * h[VC_H_A]);
    if (h[VC_H_PREV] >= h[VC_H_CUR] && a3 < h[VC_H_B]) return 0;
    g = fix_log2_q(level, (int16_t)(uint16_t)(level_exp + 30), 5);
    t = 5632 * 65536 + 24576 * (int32_t)g;
    if (h[VC_H_PREV] < hi16((int32_t)h[VC_H_CUR] * 40960)
        || a3 >= (int16_t)(uint16_t)(2 * h[VC_H_B]))
        d = 5120 * 65536;
    else
        d = (int32_t)((uint32_t)(uint16_t)fix_div_s_signed((int32_t)h[VC_H_A] * 10240, h[VC_H_B]) << 16);
    r = (int16_t)(uint16_t)(((uint32_t)t - (uint32_t)d + 0x8000u) >> 16);
    if (r >= 15360) r = 15359;
    else if (r < -15359) r = -15359;
    *thr = fix_pow2_q(r, 5, 15);
    return 1;
}

int dec_vuv_carry_fill(int16_t *p, const int16_t *q, int16_t thr)
{
    int n = p[VC_L] < q[VC_L] ? p[VC_L] : q[VC_L];
    int64_t step = 2 * (int64_t)q[VC_STEP], acc = step;
    int b, used = 0;
    for (b = 0; b < n; b++, acc += step) {
        int16_t t = hi16(acc), s;
        uint32_t qmask, pmask, one;
        if (t >= 16) t = 15;
        s = (int16_t)(uint16_t)((uint16_t)t << 1);
        if (thr >= hi16(sfts((int64_t)p[VC_AMP + b] * 65536, p[VC_SHIFT]))) continue;
        used |= 1;
        one = lo32(sfts(1, s));
        qmask = ((uint32_t)(uint16_t)q[VC_MASK] << 16) | (uint16_t)q[VC_MASK + 1];
        if (((uint32_t)sext16(one) & qmask) == 0) continue;
        used |= 2;
        pmask = ((uint32_t)(uint16_t)p[VC_MASK] << 16) | (uint16_t)p[VC_MASK + 1];
        pmask = (pmask & (uint32_t)sext16(~lo32(sfts(3, s)))) | one;
        p[VC_MASK] = (int16_t)(uint16_t)(pmask >> 16);
        p[VC_MASK + 1] = (int16_t)(uint16_t)pmask;
    }
    return used;
}

int dec_amp_sum_limit(int16_t *p)
{
    int L = p[VC_L], k;
    int64_t a = sfts(util_sum16(p + VC_AMP, L), (int16_t)(uint16_t)(p[VC_SHIFT] + 10));
    int32_t x;
    int16_t m, e;
    if (hi16(a) <= AMP_SUM_MAX) return 0;
    x = (int32_t)lo32(a);
    k = norm32(x);
    m = fix_div_norm((int32_t)AMP_SUM_MAX << 22, hi16((int64_t)x * ((int64_t)1 << k)), 0,
                     (int16_t)(6 - k), &e);
    fix_mult_array(p + VC_AMP, p + VC_AMP, L, m);
    p[VC_SHIFT] = (int16_t)(uint16_t)(e + p[VC_SHIFT]);
    return 1;
}

void dec_vuv_carry_amp_limit(int16_t *p, const int16_t *q, const int16_t *h,
                                     int16_t level, int16_t level_exp)
{
    int16_t thr;
    if (dec_vuv_carry_threshold(level, level_exp, h, &thr)) dec_vuv_carry_fill(p, q, thr);
    (void)dec_amp_sum_limit(p);
}
