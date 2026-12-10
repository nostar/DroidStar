/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_UTIL_HPF_IIR32_H
#define CLEAN_UTIL_HPF_IIR32_H

#include <stdint.h>

enum {
    HPF_X1 = 0,
    HPF_U1 = 1,
    HPF_V1 = 2,
    HPF_Y1 = 3,
    HPF_V2 = 4,
    HPF_Y2 = 5,
    HPF_NSTATE = 6
};

void util_hpf_iir32(int32_t *y, const int32_t *x, int32_t st[HPF_NSTATE], int n);

#endif
