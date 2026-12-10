/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_band_measure_frame.h"
#include "spec_band_energies_fixed.h"
#include "fix_align_exp32.h"

int vuv_band_measure_frame_reads(int16_t f0, uint8_t used[SHBE_BINS], int *nbands)
{
    uint8_t u2[SBEF_BINS];
    int16_t first[VUV_BANDS], last[VUV_BANDS];
    int i, nb, shift;
    if (spec_harmonic_band_energies_reads(f0, used, &nb) || nb < 2 || nb > VUVF_MAX_BANDS)
        return 1;
    if (spec_band_energies_fixed_reads(f0, (int16_t)nb, u2))
        return 1;
    for (i = 0; i < SHBE_BINS; i++) used[i] |= u2[i];

    vuv_band_edges(f0, (int16_t)nb, first, last, &shift);
    for (i = 0; i < VUV_BANDS; i++)
        if ((int16_t)(uint16_t)((uint16_t)last[i] - (uint16_t)first[i]) >= 0 && (first[i] < 0 || last[i] < first[i]))
            return 1;
    *nbands = nb;
    return 0;
}

int vuv_band_measure_frame(int16_t score_min[VUV_BANDS], const int32_t spec[SHBE_BINS], int16_t f0)
{
    uint8_t used[SHBE_BINS];
    int32_t mant[SHBE_MAX_BANDS], den[VUVF_MAX_BANDS + 1], num[VUVF_MAX_BANDS + 1];
    int16_t ex[SHBE_MAX_BANDS], e_den, e_num;
    int nb;
    if (vuv_band_measure_frame_reads(f0, used, &nb))
        return 1;

    (void)spec_harmonic_band_energies(mant, ex, spec, f0);
    den[0] = 0;
    e_den = fix_align_exp32(den + 1, mant, ex, nb);

    (void)spec_band_energies_fixed(mant, ex, spec, f0, (int16_t)nb);
    num[0] = 0;
    e_num = fix_align_exp32(num + 1, mant, ex, nb);
    vuv_band_measures(score_min, num, e_num, den, e_den, f0, (int16_t)nb);
    return 0;
}
