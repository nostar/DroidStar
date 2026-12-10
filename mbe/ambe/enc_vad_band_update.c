/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_band_update.h"
#include "fix_add_float.h"
#include "fix_div_norm.h"
#include "fix_log2.h"
#include "fix_float_lt.h"
#include "enc_vad_band_weights.h"
#include "enc_vad_band_track.h"
#include "enc_vad_band_reset.h"
#include "enc_vad_band_diff_update.h"
#include "enc_vad_gain_accum.h"

enum {
    RESET_CNT = 300, RESET_TRK_M = 32767, RESET_TRK_E = 5,
    DIFF_CNT0_M = 32000, DIFF_CNT0_E = 10,
    TH_MIN = 256, TH_MAX = 512, TH_E = 7
};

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
    return v >= 0 ? v >> n : -((-(v + 1)) >> n) - 1;
}

static int16_t w16(int32_t v) { return (int16_t)(uint16_t)((uint32_t)v & 0xFFFFu); }
static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }
static int64_t hiw(int16_t x) { return (int64_t)x * 65536; }

static int16_t exp40(int64_t v)
{
    uint64_t u = (uint64_t)w40(v) & 0xFFFFFFFFFFull;
    unsigned s = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    if (v == 0) return 0;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == s; b--) n++;
    return (int16_t)(n - 8);
}

static int64_t sfts(int64_t v, int n, int satd)
{
    v = g31(v);
    if (n < 0) return asr(v, -n);
    if (v > (INT32_MAX >> n) || v < -((int64_t)1 << (31 - n))) {
        if (satd) return v > 0 ? INT32_MAX : INT32_MIN;
    }
    return w40((int64_t)((uint64_t)v << n));
}

static int64_t sfts_t(int64_t v, int16_t t, int satd)
{
    int n = t > 31 ? 31 : t < -32 ? -32 : t;
    return sfts(v, n, satd);
}

static int16_t rnd_sat_hi(int64_t v)
{
    v += 0x8000;
    return v > INT32_MAX ? (int16_t)0x7FFF : hi16(v);
}

static int add_ok(int16_t m1, int16_t e1, int16_t m2, int16_t e2)
{
    int32_t d = (int32_t)e2 - e1, wd = w16(d), nwd = w16(-wd);
    return !(m1 != 0 && m2 != 0 && wd < 32 && nwd < 32
             && (d >= 32 || d <= -32 || e1 == 32767 || e2 == 32767));
}

static int in(int16_t v, int lim) { return v >= -lim && v <= lim; }

struct vad_frame {
    int16_t r, r_e;
    int16_t w[VAD_NBANDS];
    int16_t g;
    int32_t pos;
    int32_t acc;
    struct vad_bf dacc, dcnt;
    struct vad_gain_acc ga;
    int16_t pm, pe;
};

static int16_t norm_hi(int64_t v, int16_t *n)
{
    *n = exp40(v);
    return hi16(sfts_t(v, *n, 0));
}

static int band(struct vad_band_update *st, struct vad_frame *f, const int32_t cur[VAD_NBANDS],
                int16_t cur_e, int16_t count, int16_t gain, int i, uint16_t *cnt_read)
{
    int16_t na, nb, ma, mb, sm, se, se1, np, pm, pe, nf, fm, fe, lm, le, L, Le;
    int16_t lvl_m = st->lvl_m[i], lvl_e = st->lvl_e[i], trk_m = st->trk_m[i], trk_e = st->trk_e[i];
    int16_t th, am, ae, cntv, k, dm, de;
    int64_t p, frac, a, g16;
    struct vad_bf diff, acc, cnt, va, vb, vg;

    mb = norm_hi(cur[i], &nb);
    ma = norm_hi(st->prev[i], &na);
    if (!add_ok(mb, w16(cur_e - nb), ma, w16(st->prev_e - na))) return 1;
    sm = fix_add_float(mb, w16(cur_e - nb), ma, w16(st->prev_e - na), &se);

    frac = w40(((int64_t)1 << 30) + sfts(w40(-(int64_t)f->pos), 10, 0));
    p = w40(2 * (int64_t)sm * f->r);
    se1 = w16(se - 1);
    pm = norm_hi(p, &np);
    pe = w16(w16(se1 + f->r_e) - np);
    fm = norm_hi(frac, &nf);
    fe = w16(-30 - nf);
    if (!add_ok(pm, pe, fm, fe)) return 1;
    lm = fix_add_float(pm, pe, fm, fe, &le);

    if (lm == 0) {
        Le = 15;
        a = -((int64_t)1 << 31);
    } else {
        int16_t n;
        a = fix_log2(lm, le);
        n = exp40(g31(a));
        Le = w16(15 - n);
        a = sfts_t(a, n, 0);
    }
    L = hi16(a);

    {
        int16_t v = hi16(sfts_t(hiw(lvl_m), w16(lvl_e - 7), 0));
        g16 = hiw(f->g);
        th = hi16(w40(g16 - (int64_t)v * 16384));
        if (th > TH_MAX) th = TH_MAX;
        if (th < TH_MIN) th = TH_MIN;
    }
    if (!add_ok(lvl_m, lvl_e, th, TH_E)) return 1;
    am = fix_add_float(lvl_m, lvl_e, th, TH_E, &ae);

    if (count >= 8) {
        if (fix_float_lt(L, Le, am, ae)) {
            if (!in(lvl_e, 16000) || !in(Le, 16000)) return 1;
            cntv = enc_vad_band_reset(&lvl_m, &lvl_e, L, Le);
            trk_m = RESET_TRK_M;
            trk_e = RESET_TRK_E;
        } else {
            *cnt_read |= (uint16_t)(1u << i);
            if (st->cnt[i] > 0) {
                if (!in(trk_e, 16000) || !in(Le, 16000)) return 1;
                cntv = enc_vad_band_track(&trk_m, &trk_e, L, Le, th, st->cnt[i]);
            } else {
                lvl_m = trk_m;
                lvl_e = trk_e;
                cntv = RESET_CNT;
                trk_m = RESET_TRK_M;
                trk_e = RESET_TRK_E;
            }
        }
    } else {

        int16_t nq, qm, qe, nc, den;
        int64_t c1;
        qm = norm_hi(w40(2 * (int64_t)lvl_m * count), &nq);
        qe = w16(w16(lvl_e - nq) + 15);
        if (!add_ok(qm, qe, L, Le)) return 1;
        qm = fix_add_float(qm, qe, L, Le, &qe);
        c1 = w40(0x10000 + hiw(count));
        nc = exp40(g31(c1));
        den = hi16(sfts_t(c1, nc, 0));
        lvl_m = fix_div_norm((int32_t)hiw(qm), den, qe, w16(15 - nc), &lvl_e);
        cntv = RESET_CNT;
        trk_m = RESET_TRK_M;
        trk_e = RESET_TRK_E;
    }
    st->cnt[i] = cntv;
    st->trk_m[i] = trk_m;
    st->trk_e[i] = trk_e;
    st->lvl_m[i] = lvl_m;
    st->prev[i] = cur[i];
    st->lvl_e[i] = lvl_e;

    if (!in(lvl_e, 8000) || !in(Le, 8000) || !in(se1, 8000)
        || (i < 6 && (!in(f->dacc.e, 8000) || !in(f->dcnt.e, 8000)))) return 1;
    va.m = lvl_m; va.e = lvl_e;
    vb.m = L; vb.e = Le;
    vg.m = sm; vg.e = se1;
    acc = f->dacc;
    cnt = f->dcnt;
    if (enc_vad_band_diff_update(&diff, &acc, &cnt, va, vb, vg, (int16_t)i)) {
        f->dacc = acc;
        f->dcnt = cnt;
    }
    dm = diff.m;
    de = diff.e;

    k = hi16(w40(2 * (int64_t)f->w[i] * gain));
    f->ga.ym = st->peak;
    if (!in(f->ga.xe, 4000) || !in(f->ga.ye, 4000)
        || (L != 0 && (!in(f->ga.he, 4000) || !in(f->ga.ge, 4000)
                       || !in(se1, 4000) || !in(Le, 4000) || !in(lvl_e, 4000)))) return 1;
    {
        struct vad_gain_acc keep = f->ga;
        enc_vad_gain_accum(&f->ga, sm, se1, L, Le, lvl_m, lvl_e, (int16_t)i, k);
        if (L == 0) {
            f->ga.hm = keep.hm; f->ga.he = keep.he;
            f->ga.gm = keep.gm; f->ga.ge = keep.ge;
        }
    }
    st->peak = f->ga.ym;

    if ((i & 1) == 0) {
        f->pm = dm;
        f->pe = de;
    } else {
        if (!add_ok(f->pm, f->pe, dm, de)) return 1;
        f->pm = fix_add_float(f->pm, f->pe, dm, de, &f->pe);
        st->pair_m[i / 2] = hi16(sfts_t(hiw(f->pm), w16(f->pe - 7), 0));
    }
    if (g31(f->pos) == 0)
        st->diff0 = hi16(sfts_t(hiw(dm), w16(de - 5), 0));

    f->acc = (int32_t)g31(w40((int64_t)f->acc + sfts_t(hiw(L), w16(Le - 11), 0)));
    f->g = hi16(w40(g16 - 0x100000));
    f->pos = (int32_t)g31(w40((int64_t)f->pos + 32768));
    return 0;
}

int enc_vad_band_update(struct vad_band_update *st, const int32_t cur[VAD_NBANDS],
                                int16_t cur_e, int16_t t1, int16_t count, int16_t gain,
                                int16_t g0, int16_t *ret, uint16_t *cnt_read)
{
    struct vad_frame f;
    int16_t n, m, e;
    int64_t a;
    int i;

    *cnt_read = 0;
    *ret = 0;

    m = norm_hi(hiw(t1), &n);
    f.r = fix_div_norm((int32_t)hiw(23445), m, 0, w16(15 - n), &f.r_e);
    enc_vad_band_weights(f.w, st->lvl_m, st->lvl_e);
    f.g = hi16(w40((int64_t)g0 * 5442 - hiw(512)));
    f.pos = 0;
    f.acc = 0;
    f.dacc.m = 0; f.dacc.e = 0;
    f.dcnt.m = DIFF_CNT0_M; f.dcnt.e = DIFF_CNT0_E;
    f.ga.hm = f.ga.he = f.ga.gm = f.ga.ge = 0;
    f.ga.xm = f.ga.xe = f.ga.ym = f.ga.ye = 0;
    f.pm = f.pe = 0;
    st->peak = 0;

    for (i = 0; i < VAD_NBANDS; i++)
        if (band(st, &f, cur, cur_e, count, gain, i, cnt_read)) return 1;

    f.acc = (int32_t)g31(w40((int64_t)f.acc + hiw(1792)));
    a = w40((int64_t)hi16(f.acc) * 39452);
    a = w40(a + (int64_t)st->avg * 52428);
    st->avg = hi16(a);

    m = fix_div_norm((int32_t)hiw(f.dacc.m), f.dcnt.m, f.dacc.e, f.dcnt.e, &e);
    st->score = hi16(sfts_t(hiw(m), w16(e - 2), 1));

    st->peak = rnd_sat_hi(sfts_t((int64_t)st->peak * 13106, w16(f.ga.ye - 3), 1));

    if (f.ga.ge > 2)
        m = fix_div_norm((int32_t)hiw(f.ga.hm), f.ga.gm, f.ga.he, f.ga.ge, &e);
    else
        m = fix_div_norm((int32_t)hiw(f.ga.hm), 16384, f.ga.he, 3, &e);
    st->prev_e = cur_e;
    *ret = rnd_sat_hi(sfts_t(hiw(m), w16(e - 3), 1));
    return 0;
}
