/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_ENH_APPLY_WEIGHTS_H
#define CLEAN_SPEC_ENH_APPLY_WEIGHTS_H

#include <stdint.h>

int spec_enh_apply_weights(int16_t *amp, int n, int16_t *amp_exp, const int16_t *cosl,
                           int16_t cross_m, int16_t cross_e, int16_t sum_m, int16_t sum_e);

#endif
