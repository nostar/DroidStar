/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_analysis.h"
#include "clean.h"
#include "spec_frame_power_spectrum.h"
#include "enc_abs_sum_decim8.h"
#include "pitch_lookahead_select.h"
#include "enc_energy_ratio128.h"
#include "vuv_band_measure_combine.h"

enum {
    VA_FFT_LOG2N = 8,
    VA_FFT_N = 1 << VA_FFT_LOG2N,
    VA_FFT_NYQ = 1,
    VA_POWER_N = VA_FFT_N / 2 + VA_FFT_NYQ,
    VA_SCALE_OFFSET = -7,
    VA_WIN_OFF = 0,
    VA_WIN_N = VA_NSAMP / 2 + 1,
    VA_RATIO_N = 128,
    VE_ENV_N = 32
};

static const uint16_t vuv_window[VA_WIN_N] = {
    0x0b34, 0x0c79, 0x0dcb, 0x0f2b, 0x1097, 0x1210, 0x1396, 0x1528,
    0x16c6, 0x1870, 0x1a25, 0x1be5, 0x1db0, 0x1f86, 0x2165, 0x234e,
    0x2540, 0x273b, 0x293e, 0x2b49, 0x2d5a, 0x2f72, 0x3190, 0x33b3,
    0x35db, 0x3807, 0x3a36, 0x3c68, 0x3e9c, 0x40d1, 0x4307, 0x453d,
    0x4772, 0x49a6, 0x4bd7, 0x4e06, 0x5031, 0x5257, 0x5478, 0x5693,
    0x58a7, 0x5ab4, 0x5cb9, 0x5eb5, 0x60a7, 0x628f, 0x646d, 0x663e,
    0x6803, 0x69bb, 0x6b66, 0x6d02, 0x6e8f, 0x700d, 0x717b, 0x72d8,
    0x7425, 0x755f, 0x7688, 0x779e, 0x78a2, 0x7992, 0x7a6e, 0x7b37,
    0x7beb, 0x7c8b, 0x7d16, 0x7d8b, 0x7dec, 0x7e37, 0x7e6d, 0x7e8e,
    0x7e98
};

static int32_t dbl_at(const int16_t *p)
{
    return (int32_t)(((uint32_t)(uint16_t)p[0] << 16) | (uint16_t)p[1]);
}

void vuv_analysis(int16_t st[VA_WORDS], int16_t env[VE_WORDS], const int16_t x[VA_NSAMP], int16_t half)
{
    int16_t frame[SFPS_MAX_N + 2], w[VA_WIN_N], scale, e, r;
    int32_t pw[VA_POWER_N], num[VA_RATIO_N], den[VA_RATIO_N];
    int i;

    util_copy16((uint16_t *)st + VA_PS2, (const uint16_t *)st + VA_PS1, VA_PS_WORDS);
    st[VA_SCALE2] = st[VA_SCALE1];
    util_copy16((uint16_t *)st + VA_PS1, (const uint16_t *)st + VA_PS0, VA_PS_WORDS);
    st[VA_SCALE1] = st[VA_SCALE0];

    for (i = 0; i < VA_WIN_N; i++) w[i] = (int16_t)vuv_window[i];
    scale = spec_frame_power_spectrum(frame, pw, x, VA_NSAMP, w, VA_WIN_OFF, VA_FFT_LOG2N, VA_FFT_NYQ,
                                      VA_SCALE_OFFSET);
    for (i = 0; i < VA_POWER_N; i++) {
        st[VA_PS0 + 2 * i] = (int16_t)(uint16_t)((uint32_t)pw[i] >> 16);
        st[VA_PS0 + 2 * i + 1] = (int16_t)(uint16_t)(uint32_t)pw[i];
    }
    st[VA_SCALE0] = scale;

    env[VE_EXP2] = env[VE_EXP1];
    env[VE_EXP1] = env[VE_EXP0];
    util_copy16((uint16_t *)env + VE_ENV2, (const uint16_t *)env + VE_ENV1, 2 * VE_ENV_N);
    env[VE_EXP0] = enc_abs_sum_decim8(env + VE_ENV0, frame,
                                      (int16_t)(scale >= 0 ? scale / 2 : -((-scale + 1) / 2)));

    if (half <= 0) return;

    pitch_lookahead_select(st + VA_PSCORE, st + VA_PVAL);
    for (i = 0; i < VA_RATIO_N; i++) {
        num[i] = dbl_at(st + VA_PS1 + 2 * i);
        den[i] = dbl_at(st + VA_PS0 + 2 * i);
    }
    r = enc_energy_ratio128(num, st[VA_SCALE1], den, st[VA_SCALE0], &e);
    st[VA_RATIO_E] = (int16_t)(uint16_t)((uint32_t)(uint16_t)st[VA_WA_EXP] + (uint16_t)e);
    vuv_band_measure_combine(st + VA_BAND_OUT, st + VA_BAND_E, st + VA_BAND_MA, st + VA_BAND_MB, st + VA_BAND_WA,
                             st[VA_WA_EXP], st + VA_BAND_WB, st[VA_WB_EXP], r);
}
