/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_f0_lsq_update.h"
#include "fix_add_float.h"
#include "fix_div_norm.h"

static int64_t mant(int64_t v, int16_t *nexp)
{
    int k = 0;
    if (v == 0) { *nexp = (int16_t)-32768; return 0; }
    while (v >= ((int64_t)1 << 31) || v < -((int64_t)1 << 31)) {
        v = v >= 0 ? v / 2 : -((-(v + 1)) / 2) - 1;
        k--;
    }
    while (v >= -((int64_t)1 << 30) && v < ((int64_t)1 << 30)) { v *= 2; k++; }
    *nexp = (int16_t)-k;
    return v;
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }
static int16_t add16(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a + (uint16_t)b); }

static int fadd_ok(int16_t m1, int16_t e1, int16_t m2, int16_t e2)
{
    int32_t d = (int32_t)e2 - e1, wd = (int16_t)(uint16_t)d, nwd = (int16_t)(uint16_t)(-wd);
    return !(m1 != 0 && m2 != 0 && wd < 32 && nwd < 32
             && (d >= 32 || d <= -32 || e1 == 32767 || e2 == 32767));
}

int pitch_f0_lsq_update(int16_t st[F0LSQ_WORDS], int16_t k)
{
    int16_t n1, n2, n3, e, ewk, m, ex;
    int64_t wk = mant(2 * (int64_t)st[F0LSQ_W] * k, &n1);
    int64_t t;
    ewk = add16(add16(n1, st[F0LSQ_W_EXP]), 15);

    t = mant(2 * (int64_t)st[F0LSQ_POS] * hi16(wk), &n2);
    m = hi16(t);
    ex = add16(add16(ewk, st[F0LSQ_POS_EXP]), n2);
    if (!fadd_ok(st[F0LSQ_NUM], st[F0LSQ_NUM_EXP], m, ex)) return 1;
    st[F0LSQ_NUM] = fix_add_float(st[F0LSQ_NUM], st[F0LSQ_NUM_EXP], m, ex, &e);
    st[F0LSQ_NUM_EXP] = e;

    t = mant(2 * (int64_t)k * hi16(wk), &n3);
    m = hi16(t);
    ex = add16(add16(ewk, n3), 15);
    if (!fadd_ok(st[F0LSQ_DEN], st[F0LSQ_DEN_EXP], m, ex)) return 1;
    st[F0LSQ_DEN] = fix_add_float(st[F0LSQ_DEN], st[F0LSQ_DEN_EXP], m, ex, &e);
    st[F0LSQ_DEN_EXP] = e;
    if (st[F0LSQ_DEN] > 0) {
        st[F0LSQ_F0] = fix_div_norm((int32_t)st[F0LSQ_NUM] * 65536, st[F0LSQ_DEN],
                                    st[F0LSQ_NUM_EXP], st[F0LSQ_DEN_EXP], &e);
        st[F0LSQ_F0_EXP] = e;
    }
    return 0;
}
