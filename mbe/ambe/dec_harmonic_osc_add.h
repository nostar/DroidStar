/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_HARMONIC_OSC_ADD_H
#define CLEAN_DEC_HARMONIC_OSC_ADD_H

#include <stdint.h>

int dec_harmonic_osc_add(int32_t *out, int n, int32_t *phase, int16_t inc, const int16_t tab[257],
                         int32_t win, int16_t win_step, int shift);

#endif
