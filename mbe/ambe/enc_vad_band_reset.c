/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_band_reset.h"
#include "fix_add_float.h"
#include "fix_float_lt.h"

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == (u >> 31)) n++;
    return n;
}

static int16_t norm_hi(int32_t v, int *k)
{
    *k = norm32(v);
    return (int16_t)(((int32_t)((uint32_t)v << *k)) >> 16);
}

int16_t enc_vad_band_reset(int16_t *m, int16_t *e, int16_t new_m, int16_t new_e)
{
    int16_t om = *m, oe = *e, oh, nh, ne2;
    int k1, k2;
    if (fix_float_lt(new_m, new_e, om, oe) && fix_float_lt(new_m, new_e, -28672, 5)) {
        oh = norm_hi((int32_t)om * 32768, &k1);
        nh = norm_hi((int32_t)new_m * 32768, &k2);
        ne2 = (int16_t)(new_e - k2);
    } else {
        oh = norm_hi((int32_t)om * 58982, &k1);
        nh = norm_hi((int32_t)new_m * 52428, &k2);
        ne2 = (int16_t)(new_e - k2 - 3);
    }
    *m = fix_add_float(nh, ne2, oh, (int16_t)(oe - k1), e);
    return 300;
}
