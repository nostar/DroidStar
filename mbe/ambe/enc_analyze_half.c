/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_analyze_half.h"
#include "util_fill16.h"
#include "clean.h"
#include "enc_input_hpf_gain.h"
#include "enc_analysis_half.h"
#include "vuv_analysis.h"
#include "enc_tone_detect_update.h"

#define VA_X_OFFSET 55

static int32_t rd_dbl(const int16_t *w)
{
    return (int32_t)(((uint32_t)(uint16_t)w[0] << 16) | (uint16_t)w[1]);
}

static void input_stage(int16_t st[ENC_ST_WORDS], const int16_t *x, int n)
{
    int16_t *in = st + ENC_ST_INHIST;
    int32_t hpf[HPF_NSTATE];
    int i;

    util_copy16((uint16_t *)in, (const uint16_t *)(in + n), EAH2_HIST_WORDS - n);
    for (i = 0; i < HPF_NSTATE; i++) hpf[i] = rd_dbl(st + EAH2_HPF_STATE + 2 * i);
    enc_input_hpf_gain(in + EAH2_HIST_WORDS - n, x, hpf, n);
    for (i = 0; i < HPF_NSTATE; i++) {
        st[EAH2_HPF_STATE + 2 * i] = (int16_t)(uint16_t)((uint32_t)hpf[i] >> 16);
        st[EAH2_HPF_STATE + 2 * i + 1] = (int16_t)(uint16_t)hpf[i];
    }
}

static void tone_stage(int16_t st[ENC_ST_WORDS], int half, uint16_t cmode, struct enc_analyze_half_probe *probe)
{
    int32_t spec[ETD_BINS];
    int16_t exp = st[EAH2_SCALE];
    int i;

    for (i = 0; i < ETD_BINS; i++) spec[i] = rd_dbl(st + ENC_ST_BLK_00C + 2 * i);
    if (probe) {
        for (i = 0; i < ETD_BINS; i++) probe->spec[i] = spec[i];
        probe->spec_exp = exp;
    }
    enc_tone_detect_update(st + ENC_ST_TONE, half, cmode, spec, exp);
}

int enc_analyze_half(int16_t st[ENC_ST_WORDS], const int16_t *x, int n, int half, uint16_t cmode,
                     struct enc_analyze_half_probe *probe)
{
    uint16_t buf[EAH2_SAVE_WORDS];
    int32_t power[PA_BINS];
    int16_t scale = 0;
    int i;

    if (n < 1 || n > ENC_INPUT_MAX || (half != 0 && half != 1)) return -1;
    util_fill16(buf, 0, EAH2_SAVE_WORDS);
    input_stage(st, x, n);
    if (enc_analysis_half(st + ENC_ST_ESM, st + ENC_ST_BLK_00C, st + ENC_ST_VAD, st + ENC_ST_INHIST,
                          (int16_t)n, (int16_t)half, power, &scale) < 0)
        return -1;
    if (half > 0)
        for (i = 0; i < PA_BINS; i++) {
            buf[2 * i] = (uint16_t)((uint32_t)power[i] >> 16);
            buf[2 * i + 1] = (uint16_t)power[i];
        }
    vuv_analysis(st + ENC_ST_BLK_00C, st + ENC_ST_BLK_991, st + ENC_ST_INHIST + VA_X_OFFSET, (int16_t)half);
    tone_stage(st, half, cmode, probe);
    if (half == 1) {
        util_copy16((uint16_t *)(st + ENC_ST_BLK_00C), buf, EAH2_SAVE_WORDS);
        st[EAH2_SCALE] = scale;
    }
    return 0;
}
