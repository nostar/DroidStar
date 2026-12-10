/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_segment_periodicity.h"
#include "vuv_band_harmonic_energy.h"
#include "fix_one_minus_div.h"
#include "fix_align_exp16.h"

static void shift_histories(int16_t *st)
{
    int i;
    for (i = 23; i >= 0; i--) st[PSP_SCORE_HIST + i] = st[PSP_SCORE + i];
    for (i = 23; i >= 0; i--) st[PSP_ENERGY_HIST + i] = st[PSP_ENERGY + i];
    for (i = 2; i >= 0; i--) st[PSP_EXP_HIST + i] = st[PSP_ENERGY_EXP + i];
}

static int16_t band_offset(int16_t f, int k)
{
    int32_t v = f;
    return (int16_t)((v >= 0 ? v >> k : -((-(v + 1)) >> k) - 1) + 1);
}

int pitch_segment_periodicity_reads(int16_t f, uint8_t used[PSP_SEG_WORDS])
{
    return vuv_band_harmonic_energy_reads(f, band_offset(f, 11), band_offset(f, 12), used);
}

int16_t pitch_segment_periodicity(int16_t st[PSP_STATE_WORDS], const int16_t *x, int16_t f,
                                  const int16_t exp_adj[PSP_SEGMENTS])
{
    int16_t off1 = band_offset(f, 11), off2 = band_offset(f, 12);
    int16_t ex[PSP_SEGMENTS], m_h, e_h, m_e, e_e, score;
    uint16_t mask = 0, any = 0;
    int j;

    shift_histories(st);
    for (j = 0; j < PSP_SEGMENTS; j++) {
        vuv_band_harmonic_energy(x + PSP_SEG_WORDS * j, f, off1, off2, &m_h, &e_h, &m_e, &e_e);
        st[PSP_ENERGY + j] = m_e;
        ex[j] = (int16_t)(uint16_t)((uint16_t)e_e + (uint16_t)exp_adj[j]);
        score = fix_one_minus_div(m_h, e_h, m_e, e_e);
        st[PSP_SCORE + j] = score;
        mask = (uint16_t)((mask << 1) | (score < PSP_THRESHOLD ? 1u : 0u));
    }
    st[PSP_ENERGY_EXP] = fix_align_exp16(st + PSP_ENERGY, st + PSP_ENERGY, ex, PSP_SEGMENTS);
    for (j = 0; j < PSP_SEGMENTS; j++) any |= (uint16_t)st[PSP_ENERGY + j];
    if (any == 0) {
        for (j = 0; j < PSP_SEGMENTS; j++) st[PSP_ENERGY + j] = 1;
        st[PSP_ENERGY_EXP] = -30;
    }
    return (int16_t)mask;
}
