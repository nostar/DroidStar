/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_subband_power_bank.h"
#include "clean.h"
#include "fix_mpy_32_16_array.h"
#include "fix_float_vec_add32.h"
#include "fix_bfp_32to16.h"

static int16_t channel_power(int32_t pw[SSFP_POWER], const int16_t *hist, const int16_t *newx, int nnew,
                             const int16_t bounds[SSFP_BANDS + 1], const int16_t shifts[SSFP_BANDS + 1],
                             int16_t base, int gain, int16_t sel, const int16_t *st)
{
    int16_t frame[SSFP_FRAME], m, me, e;
    int32_t t[SSFP_POWER];
    int i;
    e = spec_subband_fft_power(frame, hist, newx, nnew, bounds, shifts, base, t);
    if (gain) {
        me = enc_level_atten_gain(&m, sel, st[ATT_A0], st[ATT_A1], st[ATT_B0], st[ATT_B1]);
        e = fix_mpy_32_16_array(pw, t, SSFP_POWER, m, me, e);
    } else {
        for (i = 0; i < SSFP_POWER; i++) pw[i] = t[i];
    }
    return e;
}

int16_t spec_subband_power_bank(int16_t out[SSFP_POWER], int16_t spec[SSPB_SPEC], int16_t exps[SSPB_PASSES],
                                int32_t tail[SSPB_TAIL], const int16_t *hist, const int16_t *newx, int nnew,
                                const int16_t bounds[SSFP_BANDS + 1], const int16_t shifts[SSFP_BANDS + 1],
                                const int16_t st[SSPB_STATE_WORDS])
{
    int32_t avg[SSFP_POWER], a[SSFP_POWER], b[SSFP_POWER], sum[SSFP_POWER], acc[SSFP_POWER];
    int16_t base, gate, e1, e2, e, acc_e = SSPB_ACC_E0;
    int p, i, c;

    for (i = 0; i < SSFP_POWER; i++) avg[i] = 0;
    base = util_max16(shifts, SSFP_BANDS + 1);
    gate = enc_level_gate(st[GATE_LEVEL], st[GATE_NOISE], st[GATE_METRIC_M], st[GATE_METRIC_E]);

    for (p = 0; p < SSPB_PASSES; p++) {
        c = 2 * p;
        e1 = channel_power(a, hist + SSPB_HSTRIDE * c, newx + SSPB_XSTRIDE * c, nnew, bounds, shifts, base,
                           p == 0 && gate, 0, st);
        e2 = channel_power(b, hist + SSPB_HSTRIDE * (c + 1), newx + SSPB_XSTRIDE * (c + 1), nnew, bounds,
                           shifts, base, p == 0 && gate, 1, st);
        a[0] = a[1] = 0;
        b[0] = b[1] = 0;
        e = fix_float_vec_add32(sum, a, e1, b, e2, SSFP_POWER);
        exps[p] = e;
        acc_e = fix_float_vec_add32(acc, avg, acc_e, sum, e, SSFP_POWER);
        for (i = 0; i < SSFP_POWER; i++) avg[i] = acc[i];
        (void)fix_bfp_32to16(&spec[SSFP_POWER * p], sum, SSFP_POWER, &exps[p]);
        if (p == SSPB_PASSES - 1)
            for (i = 0; i < SSPB_TAIL; i++) tail[i] = sum[SSPB_TAIL + i];
    }
    (void)fix_bfp_32to16(out, avg, SSFP_POWER, &acc_e);
    return acc_e;
}
