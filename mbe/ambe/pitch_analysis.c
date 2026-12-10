/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_analysis.h"
#include "spec_frame_power_spectrum.h"
#include "vuv_band_measure_frame.h"
#include "bits_popcount_parity.h"
#include "fix_float_lt.h"
#include "enc_gain_adjust3.h"

static const int16_t WINDOW[128] = {
    381, 789, 1223, 1685, 2174, 2693, 2859, 3030, 3204, 3382,
    3564, 3749, 3939, 4132, 4329, 4530, 4734, 4942, 5154, 5369,
    5588, 5810, 6035, 6264, 6495, 6730, 6968, 7210, 7454, 7701,
    7950, 8203, 8458, 8715, 8976, 9238, 9503, 9770, 10039, 10310,
    10583, 10857, 11134, 11412, 11691, 11972, 12254, 12537, 12821, 13106,
    13392, 13679, 13966, 14253, 14541, 14829, 15117, 15405, 15693, 15980,
    16267, 16554, 16839, 17124, 17408, 17691, 17972, 18252, 18531, 18808,
    19084, 19357, 19628, 19898, 20165, 20429, 20691, 20951, 21208, 21461,
    21712, 21960, 22204, 22445, 22682, 22916, 23146, 23372, 23594, 23812,
    24026, 24236, 24441, 24641, 24837, 25029, 25215, 25397, 25573, 25745,
    25911, 26072, 26228, 26378, 26523, 26662, 26795, 26923, 27045, 27161,
    27271, 27375, 27473, 27565, 27651, 27731, 27804, 27871, 27932, 27987,
    28035, 28077, 28112, 28141, 28164, 28180, 28190, 28193,
};

#define PA_CONF_HI     8192
#define PA_COUNT_MIN   4
#define PA_LVL_K       21770
#define PA_LVL_OFF_A   2816
#define PA_LVL_OFF_B   3328
#define PA_LVL_EXP     7
#define PA_SCORE_MAX   6554
#define PA_LV7D_MAX    7168
#define PA_DIFF_MIN    5632
#define PA_FLOOR       7209

static int lvget(struct pitch_analysis_in *in, int off, int16_t *v)
{
    if (!in->lvvalid[off]) {
        in->lvneed[off] = 1;
        return 0;
    }
    *v = in->lv[off];
    return 1;
}

static int16_t level_word(int16_t level, int32_t off)
{
    int64_t a = (int64_t)PA_LVL_K * level - ((int64_t)off << 16);
    return (int16_t)(uint16_t)(((uint64_t)a >> 16) & 0xFFFFu);
}

static int popcount8(int16_t w)
{
    int par;
    return bits_popcount_parity((int64_t)w, 8, &par);
}

int pitch_analysis(int16_t st[PA_ST_WORDS], int32_t power[PA_BINS], int16_t *scale,
                   struct pitch_analysis_in *in)
{
    int16_t S[PA_ST_WORDS], frame[SFPS_MAX_N + 2], pitch, sc, count, lvl, m0, e0, m2, e2;
    int32_t pw[PA_BINS];
    int i, rc, ok;

    for (i = PA_TRK; i < PA_ST_WORDS; i++) S[i] = st[i];

    sc = spec_frame_power_spectrum(frame, pw, in->x, PA_N, WINDOW, 0, PA_LOG2N, 0, PA_SCALE);

    in->pt.spec = pw;
    rc = pitch_track(&S[PA_HIST], &S[PA_TRK], S[PA_MASK], &in->pt, &pitch);
    if (rc != PT_OK) return rc == PT_BAD ? PA_BAD : rc;

    S[PA_MASK2] = S[PA_MASK1];
    S[PA_MASK1] = S[PA_MASK];
    if (pitch_segment_periodicity_reads(pitch, in->bused)) return PA_BAD;
    if (!in->bands_loaded) return PA_NEED_BANDS;
    S[PA_MASK] = pitch_segment_periodicity(&S[PA_PSP], in->bands, pitch, in->exp_adj);

    if (pitch > PA_LEVEL_HI && vuv_band_measure_frame(&S[PA_PSP], pw, pitch)) return PA_BAD;

    {
        int16_t bits;
        if (!lvget(in, PA_LV_BITS, &bits)) return PA_NEED_LEVEL;
        count = (int16_t)(popcount8(S[PA_MASK2]) + popcount8(S[PA_MASK]));
        if (((bits >> 2) & 7) == 0) count = 0;
    }

    if (!(S[PA_HIST + PT_CONF] > PA_CONF_HI && S[PA_HIST + PT_CONF_HIST] > PA_CONF_HI) && count >= PA_COUNT_MIN) {
        ok = lvget(in, PA_LV_LEVEL, &lvl) & lvget(in, PA_LV_M, &m0) & lvget(in, PA_LV_E, &e0);
        if (!ok) return PA_NEED_LEVEL;
        if (fix_float_lt(level_word(lvl, PA_LVL_OFF_A), PA_LVL_EXP, m0, e0) == 0) goto done;
        ok = lvget(in, PA_LV_M + 2, &m2) & lvget(in, PA_LV_E + 2, &e2);
        if (!ok) return PA_NEED_LEVEL;
        if (fix_float_lt(m2, e2, m0, e0) == 0) goto done;
        if (S[PA_PSP + 1] >= PA_SCORE_MAX) goto done;
        {
            int64_t p = 2 * (int64_t)S[PA_PSP + 1] * S[PA_PSP];
            int32_t v = (int16_t)(uint16_t)(((uint64_t)p >> 16) & 0xFFFFu);
            v *= 5;
            S[PA_PSP] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
        }
        goto done;
    }
adjust:
    {
        int16_t w[GA3_NW], lm[5] = { 0 }, le[5] = { 0 }, used[3];
        ok = 1;
        for (i = 0; i < 3; i++) {
            ok &= lvget(in, PA_LV_M + 2 * i, &lm[2 * i]);
            ok &= lvget(in, PA_LV_E + 2 * i, &le[2 * i]);
            ok &= lvget(in, PA_LV_USED + i, &used[i]);
        }
        ok &= lvget(in, PA_LV_LEVEL, &lvl);
        if (!ok) return PA_NEED_LEVEL;
        for (i = 0; i < GA3_NW; i++) w[i] = S[PA_PSP + i];
        enc_gain_adjust3(w, lm, le, used, count);
        for (i = 0; i < GA3_NW; i++) S[PA_PSP + i] = w[i];
        m0 = lm[0];
        e0 = le[0];
        m2 = lm[2];
        e2 = le[2];
    }
    if (fix_float_lt(level_word(lvl, PA_LVL_OFF_B), PA_LVL_EXP, m0, e0) == 0) goto done;
    {
        int16_t v7d, v9d;
        if (!lvget(in, PA_LV_7D, &v7d)) return PA_NEED_LEVEL;
        if (v7d >= PA_LV7D_MAX) goto done;
        if (fix_float_lt(m2, e2, m0, e0) == 0) goto done;

        if ((S[PA_MASK] & 127) != 0 || (S[PA_MASK2] & 127) != 0) goto done;
        if (!lvget(in, PA_LV_9D, &v9d)) return PA_NEED_LEVEL;
        if ((int16_t)(uint16_t)(lvl - v9d) <= PA_DIFF_MIN) goto done;
        if (S[PA_PSP] < PA_FLOOR) S[PA_PSP] = PA_FLOOR;
    }
done:
    for (i = PA_TRK; i < PA_ST_WORDS; i++) st[i] = S[i];
    for (i = 0; i < PA_BINS; i++) power[i] = pw[i];
    *scale = sc;
    return PA_OK;
}
