/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_ENH_WEIGHT_TERMS_H
#define CLEAN_SPEC_ENH_WEIGHT_TERMS_H

#include <stdint.h>

void spec_enh_weight_terms(int16_t rm0_m, int16_t rm0_e, int16_t rm1_m, int16_t rm1_e, int16_t w0,
                           int16_t *cross_m, int16_t *cross_e, int16_t *sum_m, int16_t *sum_e);

#endif
