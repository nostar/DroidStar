/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_VOICED_OSC_BANK_H
#define CLEAN_DEC_VOICED_OSC_BANK_H

#include <stdint.h>

#define DEC_OSC_BANK_MAX 20

int dec_voiced_osc_bank(int32_t *buf, int32_t c, int16_t a0, int16_t a1, int16_t b, int n, int16_t ratio,
                        int16_t shift_in, const int16_t tab[257], int16_t *last_m, int16_t *last_e);

#endif
