/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_voiced_osc_bank.h"
#include "dec_amp_envelope_table.h"
#include "dec_voiced_harmonic_synth.h"

int dec_voiced_osc_bank(int32_t *buf, int32_t c, int16_t a0, int16_t a1, int16_t b, int n, int16_t ratio,
                        int16_t shift_in, const int16_t tab[257], int16_t *last_m, int16_t *last_e)
{
    int16_t mant[DEC_OSC_BANK_MAX], expo[DEC_OSC_BANK_MAX];
    int k;
    if (n < 1 || n > DEC_OSC_BANK_MAX) return 0;
    if (dec_amp_envelope_table(c, a0, a1, b, n, mant, expo) != 0) return 0;
    for (k = 0; k < n; k++)
        if (!dec_voiced_harmonic_synth(buf, mant[k], expo[k], ratio, shift_in, tab)) return 0;
    *last_m = mant[n - 1];
    *last_e = expo[n - 1];
    return 1;
}
