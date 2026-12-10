/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_band_soft_value.h"
#include "fix_log2.h"

static int64_t sfts_sat(int64_t v, int n)
{
    int64_t x = (int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n < 0) return x >> -n;
    if (x > (((int64_t)1 << 31) - 1) >> n) return 0x7FFFFFFF;
    if (x < -(((int64_t)1 << 31) >> n)) return -(int64_t)0x80000000;
    return x * ((int64_t)1 << n);
}

void vuv_band_soft_value(int16_t out[VUV_SOFT_BANDS], int16_t flag_out[VUV_SOFT_BANDS],
                         const int16_t flag[VUV_SOFT_BANDS], const int32_t x[VUV_SOFT_BANDS],
                         const int16_t shift[VUV_SOFT_BANDS])
{
    int i;
    for (i = 0; i < VUV_SOFT_BANDS; i++) {
        int16_t t;
        int64_t v;
        flag_out[i] = flag[i];
        if (flag[i] == 0) { out[i] = 0; continue; }
        t = (int16_t)(uint16_t)(((uint64_t)sfts_sat(x[i], shift[i]) >> 16) & 0xFFFFu);
        if (t == 0) { out[i] = 32767; continue; }
        v = -sfts_sat(fix_log2(t, 0), -1) - 43316;
        if (v < 0) out[i] = 0;
        else if (v > 65534) out[i] = 32767;
        else out[i] = (int16_t)((v + 1) >> 1);
    }
}
