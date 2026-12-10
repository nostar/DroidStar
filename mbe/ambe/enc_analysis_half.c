/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_analysis_half.h"

static int run_pitch(int16_t st[EAH_ST_WORDS], const int16_t fr[EAH_FRAME], const int16_t vad[VAD_REC_WORDS],
                     const int16_t in[ESA_IN_END], int32_t power[PA_BINS], int16_t *scale)
{
    struct pitch_analysis_in pin = { 0 };
    uint8_t lvalid[PA_LV_WORDS];
    int16_t xw[EAH_FRAME];
    uint8_t xv[EAH_FRAME];
    int i, iter, rc = PA_BAD;

    for (i = 0; i < EAH_FRAME; i++) { xw[i] = 0; xv[i] = 0; }
    for (i = EAH_SPEC; i < EAH_EXPS + SSPB_PASSES; i++) { xw[i] = fr[i]; xv[i] = 1; }
    for (i = 0; i < PA_LV_WORDS; i++) lvalid[i] = 1;

    pin.x = in;
    pin.pt.x = xw + EAH_AVG;
    pin.pt.xvalid = xv + EAH_AVG;
    pin.pt.xlo = -EAH_AVG;
    pin.pt.xhi = EAH_FRAME - EAH_AVG;
    pin.bands = fr + EAH_SPEC;
    pin.exp_adj = fr + EAH_EXPS;
    pin.lv = vad;
    pin.lvvalid = lvalid;
    for (iter = 0; iter < 64; iter++) {
        rc = pitch_analysis(st, power, scale, &pin);
        if (rc == PA_NEED_MARKS) continue;
        if (rc == PA_NEED_BANDS) { pin.bands_loaded = 1; continue; }
        break;
    }
    return rc == PA_OK ? 0 : -1;
}

int enc_analysis_half(int16_t rec[ESM_SIZE], int16_t st[EAH_ST_WORDS], int16_t vad[VAD_REC_WORDS],
                      const int16_t in[ESA_IN_END], int16_t step, int16_t half, int32_t power[PA_BINS],
                      int16_t *scale)
{
    int16_t fr[EAH_FRAME] = { 0 }, avg[SSFP_POWER], spec[SSPB_SPEC], exps[SSPB_PASSES];
    int32_t energies[SSM_BANDS], tail[SSPB_TAIL];
    int16_t nsub, len, rem;
    int i;

    nsub = enc_subband_mag_steps(rec[ESM_POS], step, &len, &rem);
    if (nsub < ESA_NSUB_MIN || nsub > ESM_MAXSUB) return -1;
    if (enc_subband_analysis(rec, step, half, in + ESA_IN_END - len - rem, energies, st + ESA_TF_STATE, vad,
                             avg, spec, tail, exps) < 0)
        return -1;
    if (half <= 0) {
        *scale = 0;
        return 0;
    }

    for (i = 0; i < SSPB_SPEC; i++) fr[EAH_SPEC + i] = spec[i];
    for (i = 0; i < SSPB_PASSES; i++) fr[EAH_EXPS + i] = exps[i];
    for (i = 0; i < SSFP_POWER; i++) fr[EAH_AVG + i] = avg[i];
    return run_pitch(st, fr, vad, in, power, scale);
}
