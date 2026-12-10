/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_subband_analysis.h"
#include "clean.h"

#define ESA_TRACK (ESM_MAXSUB + SSM_TRACK_STRIDE * (SSM_BANDS - 1))

static int power_bank_layout_ok(const int16_t *rec)
{
    const int16_t *bounds = &rec[ESM_AGE], *shifts = &rec[ESM_EXP];
    int i, sh;
    for (i = 0; i <= SSFP_BANDS; i++)
        if (bounds[i] < 0 || bounds[i] > SSFP_N) return 0;
    if (bounds[SSFP_BANDS] < SSFP_N) {
        sh = (int16_t)(uint16_t)((uint16_t)shifts[SSFP_BANDS] - (uint16_t)util_max16(shifts, SSFP_BANDS + 1));
        if (sh < -32 || sh > 31) return 0;
    }
    return 1;
}

int enc_subband_analysis(int16_t rec[ESM_SIZE], int16_t step, int16_t half, const int16_t *win,
                         int32_t acc[SSM_BANDS], int16_t tf[TFPK_WORDS], int16_t vad[VAD_REC_WORDS],
                         int16_t out[SSFP_POWER], int16_t spec[SSPB_SPEC], int32_t tail[SSPB_TAIL],
                         int16_t exps[SSPB_PASSES])
{
    int16_t a[TFPK_ROWS][TFPK_A_STRIDE] = { { 0 } }, b[TFPK_ROWS][TFPK_B_STRIDE];
    int16_t track[ESA_TRACK] = { 0 }, nsub, nsub2, cur_e, hist;
    uint16_t cnt_read;
    int c, k;

    nsub = enc_subband_mag_frame(rec, step, win, acc, &nsub2, &a[0][0], track);
    if (nsub < ESA_NSUB_MIN || nsub > ESM_MAXSUB) return -1;

    for (c = 0; c < TFPK_ROWS; c++)
        for (k = 0; k < TFPK_B_STRIDE; k++) b[c][k] = rec[ESA_TF_B + TFPK_B_STRIDE * c + k];
    enc_tf_peak_track(tf, a, rec[ESM_EXP + ESM_SLOTS - 1], b, (int16_t)(nsub << 1));
    for (c = 0; c < TFPK_ROWS; c++)
        for (k = 0; k < TFPK_B_STRIDE; k++) rec[ESA_TF_B + TFPK_B_STRIDE * c + k] = b[c][k];

    cur_e = (int16_t)(uint16_t)(((uint16_t)rec[ESM_EXP + ESM_SLOTS - 1] << 1) + 7u);
    if (enc_vad_frame(vad, acc, cur_e, nsub2, &hist, &cnt_read)) return -1;

    if (half > 0) {
        if (!power_bank_layout_ok(rec)) return -1;
        (void)spec_subband_power_bank(out, spec, exps, tail, &rec[ESA_HIST + nsub - 9], track, nsub,
                                      &rec[ESM_AGE], &rec[ESM_EXP], vad);
    }

    for (c = 0; c < ESA_CHANNELS; c++) {
        uint16_t *h = (uint16_t *)&rec[ESA_HIST + ESA_HIST_STRIDE * c];
        util_copy16(h, h + nsub, ESA_HIST_STRIDE - nsub);
        util_copy16(h + ESA_HIST_STRIDE - nsub, (const uint16_t *)&track[SSM_TRACK_STRIDE * c], nsub);
    }
    return nsub;
}
