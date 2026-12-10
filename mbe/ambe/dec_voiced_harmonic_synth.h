/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_VOICED_HARMONIC_SYNTH_H
#define CLEAN_DEC_VOICED_HARMONIC_SYNTH_H

#include <stdint.h>

#define DEC_VH_LAST_SAMPLE  166
#define DEC_VH_RUN_LIMIT    150
#define DEC_VH_RAMP         16

struct dec_vh_plan {
    int32_t phase;
    int32_t win_in, win_out;
    int16_t inc;
    int16_t shift;
    int start, n_in, n_flat, n_out;
};

int dec_voiced_harmonic_plan(struct dec_vh_plan *p, int16_t pos_m, int16_t pos_e, int16_t ratio,
                             int16_t shift_in);

int dec_voiced_harmonic_synth(int32_t *out, int16_t pos_m, int16_t pos_e, int16_t ratio,
                              int16_t shift_in, const int16_t tab[257]);

#endif
