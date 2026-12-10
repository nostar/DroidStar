/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_peak_search_iter.h"
#include "fix_vec_max_idx16.h"
#include "pitch_parabolic_peak.h"
#include "pitch_refine_step.h"
#include "util_sum16.h"
#include "pitch_peak_to_rest_ratio.h"
#include "pitch_f0_lsq_update.h"

enum { R_LO = 0, R_CENTRE = 1, R_PEAK_LO = 2, R_PEAK_HI = 3 };

struct search {
    const int16_t *x;
    const uint8_t *valid;
    int lo, hi;
    int16_t b;
    int16_t st[F0LSQ_WORDS];
    int *miss_lo, *miss_hi;
};

static int16_t add16(int a, int b) { return (int16_t)(uint16_t)((unsigned)a + (unsigned)b); }

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

static void mant_exp(int32_t v, int16_t *m, int16_t *e)
{
    int k = norm32(v);
    *m = (int16_t)(uint16_t)(((uint32_t)v << k) >> 16);
    *e = add16(15, v == 0 ? -32768 : -k);
}

static int need(struct search *sr, int lo, int hi)
{
    int i;
    if (!sr->valid || hi < lo) return 0;
    for (i = lo; i <= hi; i++)
        if ((sr->hi > sr->lo && (i < sr->lo || i >= sr->hi)) || !sr->valid[i]) { *sr->miss_lo = lo; *sr->miss_hi = hi; return 1; }
    return 0;
}

static int peak_index(struct search *sr, int16_t start, int16_t n, int16_t *idx)
{
    int16_t m;
    int len = n < 2 ? 1 : n;
    if (need(sr, start, start + len - 1)) return PITCH_SEARCH_MISS;
    *idx = add16(start, fix_vec_max_idx16(sr->x + start, len, &m));
    return PITCH_SEARCH_OK;
}

static int peak_position(struct search *sr, int16_t p, int16_t *m, int16_t *e)
{
    int16_t c = pitch_parabolic_peak_centre(p, sr->b);
    if (c < 1 || c > 0x7FFD) return PITCH_SEARCH_CONTRACT;
    if (need(sr, c - 1, c + 1)) return PITCH_SEARCH_MISS;
    mant_exp(pitch_parabolic_peak(sr->x, p, sr->b), m, e);
    return PITCH_SEARCH_OK;
}

static int band_sum(struct search *sr, int16_t start, int16_t n, int32_t *sum)
{
    if (need(sr, start, start + n - 1)) return PITCH_SEARCH_MISS;
    *sum = util_sum16(sr->x + start, n);
    return PITCH_SEARCH_OK;
}

static int step(struct search *sr, int16_t k, int *stop)
{
    int16_t r[4], peak = 0, n;
    int32_t total = 0, part = 0;
    int rc;
    *stop = pitch_refine_step(r, k, sr->st[F0LSQ_F0], sr->st[F0LSQ_F0_EXP], sr->b) == 1;
    if (*stop) return PITCH_SEARCH_OK;
    n = add16(r[R_PEAK_HI] - r[R_PEAK_LO], 1);
    if (k >= 2) {
        if ((rc = peak_index(sr, r[R_PEAK_LO], n, &peak)) != PITCH_SEARCH_OK) return rc;
        if ((rc = peak_position(sr, peak, &sr->st[F0LSQ_POS], &sr->st[F0LSQ_POS_EXP])) != PITCH_SEARCH_OK)
            return rc;
    }
    if ((rc = band_sum(sr, r[R_LO], add16(r[R_CENTRE] - r[R_LO], 1), &total)) != PITCH_SEARCH_OK) return rc;
    if ((rc = band_sum(sr, r[R_PEAK_LO], n, &part)) != PITCH_SEARCH_OK) return rc;
    sr->st[F0LSQ_W] = pitch_peak_to_rest_ratio(part, total, &sr->st[F0LSQ_W_EXP]);
    if (pitch_f0_lsq_update(sr->st, k)) return PITCH_SEARCH_CONTRACT;
    return PITCH_SEARCH_OK;
}

int pitch_peak_search_iter(const int16_t *x, const uint8_t *valid, int16_t a, int16_t b,
                           int16_t *f0, int *miss_lo, int *miss_hi)
{
    return pitch_peak_search_iter_bounded(x, valid, 0, 0, a, b, f0, miss_lo, miss_hi);
}

int pitch_peak_search_iter_bounded(const int16_t *x, const uint8_t *valid, int lo, int hi, int16_t a, int16_t b,
                                   int16_t *f0, int *miss_lo, int *miss_hi)
{
    struct search sr;
    int16_t p0, sh, k;
    int32_t v;
    int rc, stop = 0;

    sr.x = x;
    sr.valid = valid;
    sr.lo = lo;
    sr.hi = hi;
    sr.b = b;
    sr.miss_lo = miss_lo;
    sr.miss_hi = miss_hi;
    for (k = 0; k < F0LSQ_WORDS; k++) sr.st[k] = 0;

    if ((rc = peak_index(&sr, a, add16(b, -a), &p0)) != PITCH_SEARCH_OK) return rc;
    if ((rc = peak_position(&sr, p0, &sr.st[F0LSQ_F0], &sr.st[F0LSQ_F0_EXP])) != PITCH_SEARCH_OK) return rc;
    sr.st[F0LSQ_POS] = sr.st[F0LSQ_F0];
    sr.st[F0LSQ_POS_EXP] = sr.st[F0LSQ_F0_EXP];

    for (k = 1; k <= PITCH_SEARCH_STEPS && !stop; k++)
        if ((rc = step(&sr, k, &stop)) != PITCH_SEARCH_OK) return rc;

    v = (int32_t)((uint32_t)(uint16_t)sr.st[F0LSQ_F0] << 16);
    sh = add16(sr.st[F0LSQ_F0_EXP], -5);
    if (sh > 31) sh = 31;
    if (sh < -32) sh = -32;
    v = sh >= 0 ? (int32_t)((uint32_t)v << sh) : (int32_t)((int64_t)v >> -sh);
    *f0 = (int16_t)(uint16_t)((uint32_t)v >> 16);
    return PITCH_SEARCH_OK;
}
