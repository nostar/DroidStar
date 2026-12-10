/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_voiced_harmonic_synth.h"
#include "fix_ceil_hi.h"
#include "fix_div_norm.h"
#include "fix_add_float.h"
#include "fix_floor_hi.h"
#include "dec_harmonic_osc_add.h"
#include "dec_osc_phase_step.h"

static int16_t w16(int32_t x) { return (int16_t)(uint16_t)(uint32_t)x; }
static int16_t hi16(uint32_t x) { return (int16_t)(uint16_t)(x >> 16); }
static int clampc(int16_t n) { return n > 31 ? 31 : n < -32 ? -32 : n; }

static uint32_t sfts32(uint32_t v, int n)
{
    int64_t s = (int32_t)v;
    if (n >= 0) return v << n;
    return (uint32_t)(s >> -n);
}

static int exp32(uint32_t v)
{
    uint32_t sgn = v >> 31;
    int n = 0, b;
    if (v == 0) return 0;
    for (b = 30; b >= 0 && ((v >> b) & 1u) == sgn; b--) n++;
    return n;
}

static int add_float_ok(int16_t m1, int16_t e1, int16_t m2, int16_t e2)
{
    int32_t d = (int32_t)e2 - e1, wd = w16(d), nwd = w16(-wd);
    return !(m1 != 0 && m2 != 0 && wd < 32 && nwd < 32
             && (d >= 32 || d <= -32 || e1 == 32767 || e2 == 32767));
}

static int floor_ok(int32_t x, int16_t q)
{
    int32_t n = w16((int32_t)q - 15);
    int64_t v;
    if (n <= 0) return 1;
    if (n > 31) return 0;
    v = (int64_t)x * ((int64_t)1 << n);
    return v <= INT32_MAX && v >= INT32_MIN;
}

int dec_voiced_harmonic_plan(struct dec_vh_plan *p, int16_t pos_m, int16_t pos_e, int16_t ratio,
                             int16_t shift_in)
{
    uint32_t X = (uint32_t)(uint16_t)pos_m << 16, R = (uint32_t)(uint16_t)ratio << 16, S, F;
    int16_t c, frac_in, frac_out, mant, dm, de, sm, se, f, lim, last, t, n;
    int er;

    p->start = p->n_in = p->n_flat = p->n_out = 0;
    p->inc = ratio;
    p->shift = w16((int32_t)shift_in - 16);

    c = hi16((uint32_t)fix_ceil_hi((int32_t)X, pos_e));
    frac_in = w16((int32_t)((((uint32_t)(uint16_t)c << 16) - sfts32(X, clampc(w16(pos_e - 15)))) >> 1));

    er = exp32(R);
    mant = hi16(sfts32(R, er));
    dm = fix_div_norm((int32_t)(16384u << 16), mant, 1, w16(-4 - er), &de);

    if (!add_float_ok(pos_m, pos_e, dm, de)) return 0;
    sm = fix_add_float(pos_m, pos_e, dm, de, &se);
    S = (uint32_t)(uint16_t)sm << 16;
    if (!floor_ok((int32_t)S, se)) return 0;
    F = (uint32_t)fix_floor_hi((int32_t)S, se);
    f = hi16(F);
    lim = f < DEC_VH_LAST_SAMPLE ? f : DEC_VH_LAST_SAMPLE;
    frac_out = w16((int32_t)((sfts32(S, clampc(w16(se - 15))) - ((uint32_t)(uint16_t)f << 16)) >> 1));

    if (lim > DEC_VH_RUN_LIMIT) {
        last = DEC_VH_LAST_SAMPLE;
    } else {
        last = w16(lim + 16);
        if (last <= 0) return 1;
    }

    p->win_in = (int32_t)((uint32_t)(int32_t)frac_in * 2u);
    p->win_out = (int32_t)(0xF0000u + (uint32_t)(int32_t)frac_out * 2u);
    p->phase = (int32_t)sfts32((uint32_t)(uint64_t)(2 * (int64_t)frac_in * ratio), -11);
    if (c < 0) {
        int16_t negc = w16(-(int32_t)c);
        p->phase = (int32_t)((uint32_t)p->phase
                             + sfts32((uint32_t)(uint64_t)(2 * (int64_t)ratio * negc), 4));
        if (c >= -DEC_VH_RAMP)
            p->win_in = (int32_t)((uint32_t)p->win_in - ((uint32_t)(uint16_t)c << 16));
        else
            p->win_in = (int32_t)((uint32_t)p->win_in + 0x100000u);
        if (lim < 0)
            p->win_out = (int32_t)(((uint32_t)(uint16_t)lim << 16) + (uint32_t)p->win_out + 0x10000u);
        t = 0;
    } else {
        t = c;
    }
    p->start = t;

    n = w16(w16(c - t) + DEC_VH_RAMP);
    if (n > 0) { p->n_in = n; t = w16(c + DEC_VH_RAMP); }
    n = w16(w16(lim - t) + 1);
    if (n > 0) { p->n_flat = n; t = w16(lim + 1); }
    n = w16(w16(last - t) + 1);
    if (n > 0) p->n_out = n;
    return 1;
}

int dec_voiced_harmonic_synth(int32_t *out, int16_t pos_m, int16_t pos_e, int16_t ratio,
                              int16_t shift_in, const int16_t tab[257])
{
    struct dec_vh_plan p;
    int32_t ph, *o;
    int k, sh;

    if (!dec_voiced_harmonic_plan(&p, pos_m, pos_e, ratio, shift_in)) return 0;
    ph = p.phase;
    o = out + p.start;
    sh = clampc(p.shift);
    if (p.n_in > 0 && !dec_harmonic_osc_add(o, p.n_in, &ph, p.inc, tab, p.win_in, 1, sh)) return 0;
    o += p.n_in;
    for (k = 0; k < p.n_flat; k++) {
        int64_t v = dec_osc_phase_step(&ph, p.inc, tab), sum;
        int32_t a = (int32_t)sfts32((uint32_t)(uint64_t)v, sh);
        sum = (int64_t)o[k] + a;
        o[k] = sum > INT32_MAX ? INT32_MAX : sum < INT32_MIN ? INT32_MIN : (int32_t)sum;
    }
    o += p.n_flat;
    if (p.n_out > 0 && !dec_harmonic_osc_add(o, p.n_out, &ph, p.inc, tab, p.win_out, -1, sh)) return 0;
    return 1;
}
