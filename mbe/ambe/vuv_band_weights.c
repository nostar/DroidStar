/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_band_weights.h"
#include "fix_log2_q.h"

void vuv_band_weights(int16_t w[VUV_WEIGHT_BANDS], const int16_t x[VUV_WEIGHT_BANDS],
                      int16_t upper_penalty)
{
    int i;
    for (i = 0; i < VUV_WEIGHT_BANDS; i++) {
        int32_t d;
        int64_t a;
        uint32_t lo;
        if (x[i] == 0) { w[i] = 32767; continue; }
        d = -1187 - (int32_t)fix_log2_q(x[i], 0, 6);
        if (upper_penalty != 0 && i >= 4) d -= 512;
        lo = (uint32_t)d << 16;
        a = (lo & 0x80000000u) ? (int64_t)lo - 0x100000000ll : (int64_t)lo;
        if (a < 0) a = 0;
        a = a > (0x7FFFFFFFll >> 5) ? 0x7FFFFFFFll : a << 5;
        w[i] = (int16_t)(a >> 16);
    }
}
