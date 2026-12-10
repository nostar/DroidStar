/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_gate_params_copy.h"

void util_gate_params_copy(uint16_t dst[9], const uint16_t src[9])
{
    int i;
    for (i = 0; i < 9; i++) dst[i] = src[i];
}
