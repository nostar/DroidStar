/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_band_diff_update.h"
#include "fix_add_float.h"
#include "fix_float_sub.h"

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == (u >> 31)) n++;
    return n;
}

int enc_vad_band_diff_update(struct vad_bf *diff, struct vad_bf *acc, struct vad_bf *cnt,
                                     struct vad_bf a, struct vad_bf b, struct vad_bf gain,
                                     int16_t mode)
{
    struct vad_bf d1, d2, d;
    int64_t p;
    int16_t pm, pe, m;
    d1.m = fix_float_sub(b.m, b.e, a.m, a.e, &d1.e);
    *diff = d1;
    d2.m = fix_float_sub(a.m, a.e, b.m, b.e, &d2.e);
    if (mode >= 6) return 0;
    d = d1.m >= 0 ? d1 : d2;
    p = 2 * (int64_t)d.m * gain.m;
    if (p == 0x80000000ll) {
        pm = -16384;
        pe = (int16_t)(d.e + gain.e + 1);
    } else {
        int k = norm32((int32_t)p);
        pm = (int16_t)(((int32_t)((uint32_t)(int32_t)p << k)) >> 16);
        pe = (int16_t)(d.e + gain.e - k);
    }
    m = fix_add_float(acc->m, acc->e, pm, pe, &acc->e);
    acc->m = m;
    m = fix_add_float(cnt->m, cnt->e, gain.m, gain.e, &cnt->e);
    cnt->m = m;
    return 1;
}
