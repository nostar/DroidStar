/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_HARMONIC_IFFT_H
#define CLEAN_DEC_HARMONIC_IFFT_H

#include <stdint.h>

#define DHI_N        256
#define DHI_MAX_END  127
#define DHI_NONE_EXP (-32)

int16_t dec_harmonic_ifft(int16_t spec[DHI_N + 1], int16_t *blk_exp, const int16_t *amp,
                          const int16_t *phase, const int16_t *cls, int start, int end,
                          int16_t sel, int16_t step, int16_t exp_off);

#endif
