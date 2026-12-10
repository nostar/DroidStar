/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_ENH_RM0_RM1_H
#define CLEAN_SPEC_ENH_RM0_RM1_H

#include <stdint.h>

int spec_enh_rm0_rm1(const int16_t *amp, int n, int16_t amp_exp, int16_t f0,
                     int16_t *rm0_m, int16_t *rm0_e, int16_t *rm1_m, int16_t *rm1_e,
                     int16_t *cosl);

#endif
