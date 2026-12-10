/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tf_peak_track.h"
#include "util_bfp_align_tables.h"
#include "enc_peak_hold_diff.h"
#include "fix_div_norm.h"
#include "enc_centroid7_q8.h"
#include "fix_shl_array.h"

enum {
    NCOL = 35,
    WIN = 8,
    NWIN = NCOL - WIN + 1,
    CLAMP_STEP = 20480
};

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t s32(int64_t v)
{
    uint32_t lo = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (lo & 0x80000000u) ? (int64_t)lo - ((int64_t)1 << 32) : (int64_t)lo;
}

static int64_t asr(int64_t v, int k)
{
    if (k > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

static int64_t sfts(int64_t v, int k)
{
    v = s32(v);
    return k < 0 ? asr(v, -k) : w40((int64_t)((uint64_t)v << k));
}

static int64_t sfts_t(int64_t v, int16_t t)
{
    return sfts(v, t > 31 ? 31 : t < -32 ? -32 : t);
}

static int16_t exp40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sb = (unsigned)((u >> 39) & 1u);
    int k = 0, bit;
    if (v == 0) return 0;
    for (bit = 38; bit >= 0 && (unsigned)((u >> bit) & 1u) == sb; bit--) k++;
    return (int16_t)(k - 8);
}

static int16_t wrap16(int32_t x) { return (int16_t)(uint16_t)((uint32_t)x & 0xFFFFu); }
static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }
static int16_t lo16(int64_t v) { return (int16_t)(uint16_t)((uint64_t)v & 0xFFFFu); }
static int64_t mov_hi(int16_t x) { return (int64_t)x * 65536; }
static int16_t asr1(int16_t x) { return (int16_t)(x >= 0 ? x >> 1 : -((-(x + 1)) >> 1) - 1); }

static int16_t div_q15(int16_t q, int16_t e)
{
    return hi16(sfts_t(mov_hi(q), wrap16(e - 1)));
}

static void shift_history(int16_t st[TFPK_WORDS])
{
    int j, k;
    for (j = 3; j >= 0; j--) {
        for (k = 0; k < 4; k++)
            st[k * TFPK_HIST + j + 1] = st[k * TFPK_HIST + j];
        for (k = 0; k < TFPK_BANDS; k++)
            st[TFPK_BAND + TFPK_BANDS * (j + 1) + k] = st[TFPK_BAND + TFPK_BANDS * j + k];
    }
}

static int64_t col_b(int16_t b[TFPK_ROWS][TFPK_B_STRIDE], int c)
{
    int64_t s = 0;
    int r;
    for (r = 1; r < TFPK_ROWS; r++) s = w40(s + b[r][c]);
    return s;
}

static int64_t col_a(int16_t a[TFPK_ROWS][TFPK_A_STRIDE], int c)
{
    int64_t s = 0;
    int r;
    for (r = 1; r < TFPK_ROWS; r++) s = w40(s + a[r][c]);
    return s;
}

static int64_t pair_sum(const int16_t *row0, const int16_t *row1, int c, int cnt)
{
    int64_t s0 = 0, s1 = 0;
    int k;
    for (k = 0; k < cnt; k++) s0 = w40(s0 + row0[c + k]);
    for (k = 0; k < cnt; k++) s1 = w40(s1 + row1[c + k]);
    return w40(s0 + s1);
}

void enc_tf_peak_track(int16_t st[TFPK_WORDS],
                               int16_t a[TFPK_ROWS][TFPK_A_STRIDE], int16_t ea,
                               int16_t b[TFPK_ROWS][TFPK_B_STRIDE], int n)
{
    const int nb = 38 - n;
    const int na = NCOL - nb;
    const int b0 = n - 18;
    int32_t col[NCOL];
    int16_t eb_old, E, emax, ediff, negd, e_tot, e_best, t, ratio, c, e;
    int64_t acc, accb, tot, win, best;
    int32_t ntot, nbest;
    int16_t bin[TFPK_ROWS - 1][BFP_B_COLS];
    int i, k, r, best_i, nwb, nwa, offa;

    shift_history(st);
    eb_old = st[TFPK_EXP_B];
    for (r = 0; r < TFPK_ROWS - 1; r++)
        for (k = 0; k < BFP_B_COLS; k++) bin[r][k] = b[r + 1][20 + k];
    E = util_bfp_align_tables(&a[1], ea, (const int16_t (*)[BFP_B_COLS])bin, eb_old, n);
    enc_peak_hold_diff(&a[1][0], (int16_t)n);

    if (eb_old < E) { emax = E; ediff = wrap16(E - eb_old); }
    else { emax = eb_old; ediff = wrap16(eb_old - E); }
    negd = wrap16(-(int32_t)ediff);

    accb = 0;
    for (k = 0; k < nb; k++) {
        int64_t s = col_b(b, b0 + k);
        accb = w40(accb + s);
        col[k] = (int32_t)s32(sfts_t(s, negd));
    }
    acc = 0;
    for (k = 0; k < na; k++) {
        int64_t s = col_a(a, k);
        col[nb + k] = (int32_t)s32(s);
        acc = w40(acc + s);
    }
    tot = w40(sfts_t(accb, negd) + acc);

    win = 0;
    for (k = 0; k < WIN; k++) win = w40(win + col[k]);
    best = win;
    best_i = 0;
    for (i = 0; i < NWIN - 1; i++) {
        win = w40(win + col[WIN + i]);
        win = w40(win - col[i]);
        if (!(s32(best) >= s32(win))) { best_i = i + 1; best = win; }
    }

    acc = s32(tot);
    t = exp40(acc);
    ntot = (int32_t)s32(sfts_t(acc, t));
    e_tot = wrap16(emax - t);
    acc = sfts(best, 0);
    t = exp40(acc);
    nbest = (int32_t)s32(sfts_t(best, t));
    e_best = wrap16(emax - t);

    if (ntot == 0)
        ratio = 32767;
    else {
        int16_t q = fix_div_norm(nbest, hi16(ntot), e_best, e_tot, &e);
        acc = div_q15(q, e);
        acc = w40((int64_t)0x20000000 - sfts(acc, 15));
        ratio = hi16(sfts(acc, 2));
    }

    c = enc_centroid7_q8((const int32_t *)&col[best_i + 1], hi16(nbest), emax, e_best);
    acc = sfts(w40(mov_hi((int16_t)best_i) - 0x110000), 8);
    acc = w40(acc + mov_hi(c));
    st[TFPK_EXP] = e_tot;
    st[TFPK_POS] = lo16(sfts(sfts(acc, -16), 2));
    st[TFPK_RATIO] = ratio;
    st[TFPK_LEVEL] = hi16(ntot);

    if (nb >= best_i + WIN) { nwb = WIN; nwa = 0; offa = 0; }
    else if (best_i >= nb) { nwb = 0; nwa = WIN; offa = best_i - nb; }
    else { nwb = nb - best_i; nwa = WIN - nwb; offa = 0; }

    for (k = 0; k < nb; k++) b[0][b0 + k] = 0;
    for (k = 0; k < n + 4; k++) a[0][k] = 0;

    for (i = 0; i < TFPK_BANDS; i++) {
        const int16_t *br0 = &b[2 * i][b0], *br1 = &b[2 * i + 1][b0];
        const int16_t *ar0 = a[2 * i], *ar1 = a[2 * i + 1];
        int64_t wb = nwb > 0 ? s32(pair_sum(br0, br1, best_i, nwb)) : 0;
        int64_t wa = nwa > 0 ? pair_sum(ar0, ar1, offa, nwa) : 0;
        int64_t pb = pair_sum(br0, br1, 0, nb);
        int64_t pa = pair_sum(ar0, ar1, 0, na);
        int64_t pair = w40(sfts_t(pb, negd) + pa);
        int64_t w = sfts_t(wb, negd);
        if (s32(pair) == 0)
            st[TFPK_BAND + i] = 24576;
        else {
            int16_t tp, tw, q;
            w = w40(w + wa);
            tp = exp40(sfts(pair, 0));
            tw = exp40(sfts(w, 0));
            q = fix_div_norm((int32_t)s32(sfts_t(w, tw)), hi16(sfts_t(pair, tp)),
                             wrap16(emax - tw), wrap16(emax - tp), &e);
            acc = div_q15(q, e);
            acc = w40(sfts(acc, 13) + sfts(acc, 14));
            acc = w40((int64_t)0x18000000 - acc);
            st[TFPK_BAND + i] = hi16(sfts(acc, 2));
        }
    }

    if (nb <= 18) {
        for (r = 0; r < TFPK_ROWS; r++)
            for (k = 0; k < TFPK_B_STRIDE; k++) b[r][k] = a[r][n - 20 + k];
    } else {
        int16_t sh = wrap16(eb_old - E);
        int shc = sh > 31 ? 31 : sh < -32 ? -32 : sh;
        for (r = 0; r < TFPK_ROWS; r++) {
            fix_shl_array(&b[r][0], &b[r][n], 20 - n, shc);
            for (k = 0; k < n + 4; k++) b[r][20 - n + k] = a[r][k];
        }
    }
    st[TFPK_EXP_B] = E;

    {
        int16_t v1 = st[TFPK_POS + 1];
        if (v1 > 0) {
            int16_t d = wrap16(st[TFPK_EXP + 1] - st[TFPK_EXP]);
            if (d >= 2
                && !(st[TFPK_LEVEL + 1] < lo16(sfts_t(st[TFPK_LEVEL], wrap16(2 - d))))
                && !(asr1(st[TFPK_RATIO]) < st[TFPK_RATIO + 1])) {
                st[TFPK_POS] = wrap16(v1 - CLAMP_STEP);
                for (k = 0; k < TFPK_BANDS; k++)
                    if (st[TFPK_BAND + 8 + k] < st[TFPK_BAND + k]) st[TFPK_BAND + k] = st[TFPK_BAND + 8 + k];
            }
        }
    }
    {
        int16_t v0 = st[TFPK_POS];
        if (v0 < 0) {
            int16_t d = wrap16(st[TFPK_EXP] - st[TFPK_EXP + 1]);
            if (d >= 2
                && !(st[TFPK_LEVEL] < lo16(sfts_t(st[TFPK_LEVEL + 1], wrap16(2 - d))))
                && !(asr1(st[TFPK_RATIO + 1]) < st[TFPK_RATIO])) {
                st[TFPK_POS + 1] = wrap16(v0 + CLAMP_STEP);
                for (k = 0; k < TFPK_BANDS; k++)
                    if (st[TFPK_BAND + k] < st[TFPK_BAND + 8 + k]) st[TFPK_BAND + 8 + k] = st[TFPK_BAND + k];
            }
        }
    }
}
