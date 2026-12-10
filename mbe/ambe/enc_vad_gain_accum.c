/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_gain_accum.h"
#include "fix_add_float.h"
#include "fix_float_sub.h"
#include "fix_div_norm.h"

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == (u >> 31)) n++;
    return n;
}

static int16_t norm_prod(int64_t p, int *n)
{
    if (p == 0x80000000ll) { *n = -1; return -16384; }
    *n = norm32((int32_t)p);
    return (int16_t)(((int32_t)((uint32_t)(int32_t)p << *n)) >> 16);
}

void enc_vad_gain_accum(struct vad_gain_acc *st, int16_t t_m, int16_t t_e,
                                int16_t new_m, int16_t new_e, int16_t trk_m, int16_t trk_e,
                                int16_t mode, int16_t k)
{
    int16_t dm, de, gm, ge, sm, se, hm, he, xm, xe, e, v, lim, m;
    int32_t w;
    int64_t p;
    int n;
    if (new_m == 0) {
        if (fix_float_sub(st->xm, st->xe, st->ym, st->ye, &e) > 0) {
            st->ye = st->xe;
            st->ym = st->xm;
        }
        st->xe = 0;
        st->xm = 0;
        return;
    }
    v = (int16_t)(((int32_t)((uint32_t)(0x10000 - (int32_t)mode * 2048) << 14)) >> 16);
    p = 2 * (int64_t)k * v;
    m = norm_prod(p, &n);
    dm = fix_add_float(t_m, t_e, m, (int16_t)(-14 - n), &de);
    gm = fix_div_norm((int32_t)((uint32_t)(uint16_t)t_m << 16), dm, t_e, de, &ge);
    lim = mode == 0 ? 16384 : mode == 1 ? 24576 : 0;
    if (lim != 0) {
        if (ge == 0) {
            if (gm > lim) gm = lim;
        } else if (ge > 0) {
            ge = 0;
            gm = lim;
        }
    }
    m = fix_add_float(st->gm, st->ge, gm, ge, &st->ge);
    st->gm = m;
    sm = fix_float_sub(trk_m, trk_e, new_m, new_e, &se);
    p = 2 * (int64_t)sm * gm;
    w = p > INT32_MAX ? INT32_MAX : (int32_t)p;
    if (w < 0) w = w == INT32_MIN ? INT32_MAX : -w;
    n = norm32(w);
    hm = (int16_t)(((int32_t)((uint32_t)w << n)) >> 16);
    he = (int16_t)(se + ge - n);
    m = fix_add_float(st->hm, st->he, hm, he, &st->he);
    st->hm = m;
    xm = fix_add_float(st->xm, st->xe, hm, he, &xe);
    if (fix_float_sub(xm, xe, st->ym, st->ye, &e) > 0) {
        st->ym = xm;
        st->ye = xe;
    }
    st->xe = he;
    st->xm = hm;
}
