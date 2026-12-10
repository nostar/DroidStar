/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_band_track.h"
#include "fix_add_float.h"
#include "fix_float_sub.h"
#include "fix_float_lt.h"

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == (u >> 31)) n++;
    return n;
}

int16_t enc_vad_band_track(int16_t *m, int16_t *e, int16_t new_m, int16_t new_e,
                                   int16_t up_m, int16_t count)
{
    int16_t om = *m, oe = *e, lo_m, lo_e, hi_m, hi_e, rm, re;
    lo_m = fix_float_sub(om, oe, 16384, 2, &lo_e);
    hi_m = fix_add_float(up_m, 7, om, oe, &hi_e);
    if (fix_float_lt(new_m, new_e, lo_m, lo_e)) {
        rm = new_m;
        re = new_e;
    } else if (fix_float_lt(new_m, new_e, hi_m, hi_e)) {
        int32_t a = (int32_t)om * 58982, b = (int32_t)new_m * 52428;
        int k1 = norm32(a), k2 = norm32(b);
        int16_t am = (int16_t)(((int32_t)((uint32_t)a << k1)) >> 16);
        int16_t bm = (int16_t)(((int32_t)((uint32_t)b << k2)) >> 16);
        rm = fix_add_float(am, (int16_t)(oe - k1), bm, (int16_t)(new_e - k2 - 3), &re);
    } else {
        rm = om;
        re = oe;
    }
    *e = re;
    *m = rm;
    return (int16_t)(count - 1);
}
