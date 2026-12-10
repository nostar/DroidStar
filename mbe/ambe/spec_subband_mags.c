/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_subband_mags.h"
#include "util_window_sym.h"
#include "spec_rdft32.h"
#include "spec_cplx_power.h"
#include "fix_sqrt_vec15.h"
#include "enc_fir7_sym_stride16.h"
#include "tab_half_window_q15.h"
#include "clean.h"

static const int16_t fir7_coefs[FIR7_TAPS] = {
    -4456 , 0x0bda, 0x4c98, 0x71ec, 0x4c98, 0x0bda, -4456
};

static int32_t wrap32(uint64_t u)
{
    uint32_t v = (uint32_t)(u & 0xFFFFFFFFu);
    return v >= 0x80000000u ? (int32_t)(v - 0x80000000u) - 0x7FFFFFFF - 1 : (int32_t)v;
}

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? v >> k : -((-(v + 1)) >> k) - 1;
}

void spec_subband_mags(int16_t *track, int16_t *bands, int32_t acc[SSM_BANDS], int16_t hist[SSM_HIST],
                       const int16_t *x, int nsub, int16_t t0, int16_t t1)
{
    int16_t e = (int16_t)(uint16_t)((uint32_t)(uint16_t)t0 << 1);
    int sh = (int16_t)(uint16_t)((uint32_t)(uint16_t)e - (uint16_t)t1);
    int k, h, i, g = 0;
    if (sh > 31) sh = 31;
    if (sh < -32) sh = -32;
    for (k = 0; k < nsub; k++) {
        int16_t col[SSM_BANDS];
        for (h = 0; h < 2; h++, g++) {
            int16_t frame[SSM_WIN];
            int32_t p[SSM_BANDS];
            int16_t *m = hist + 80 + SSM_BANDS * h;
            util_window_sym(frame, x + SSM_HOP * g, tab_half_window_q15, SSM_WIN, SSM_WIN, SSM_WIN / 2);
            spec_rdft32(frame);
            spec_cplx_power(p, frame, SSM_BANDS);
            for (i = 0; i < SSM_BANDS; i++) {
                int64_t v = sh < 0 ? asr64(p[i], -sh) : (int64_t)((uint64_t)(int64_t)p[i] << sh);
                acc[i] = wrap32((uint64_t)v + (uint64_t)(int64_t)acc[i]);
            }
            m[0] = frame[0] > 0 ? frame[0] : 0;
            fix_sqrt_vec15(p + 1, m + 1, e, t0);
            for (i = 0; i < SSM_BANDS; i++) bands[SSM_BAND_OFF + g + SSM_BAND_STRIDE * i] = m[i];
        }
        enc_fir7_sym_stride16(col, hist, fir7_coefs);
        util_copy16((uint16_t *)hist, (const uint16_t *)hist + 32, 80);
        for (i = 0; i < SSM_BANDS; i++) track[k + SSM_TRACK_STRIDE * i] = col[i];
    }
}
