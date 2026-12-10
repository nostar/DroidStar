/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_SPECTRAL_ENHANCE_H
#define CLEAN_DEC_SPECTRAL_ENHANCE_H

#include <stdint.h>

#define DSE_MAX_L 56

int dec_spectral_enhance(int16_t *amp, int n, int16_t *amp_exp, int16_t f0,
                         int16_t *lvl_m, int16_t *lvl_e);

#endif
