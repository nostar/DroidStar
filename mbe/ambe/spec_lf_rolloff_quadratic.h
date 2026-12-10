/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_LF_ROLLOFF_QUADRATIC_H
#define CLEAN_SPEC_LF_ROLLOFF_QUADRATIC_H

#include <stdint.h>

enum spec_lf_rolloff_word {
    SLR_F0  = 0x06,
    SLR_AMP = 0x08
};

int spec_lf_rolloff_count(int16_t f0, int16_t limit);
void spec_lf_rolloff_quadratic(int16_t *amp, int16_t f0, int16_t limit);

#endif
