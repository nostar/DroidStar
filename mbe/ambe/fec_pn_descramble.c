/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_pn_descramble.h"

void fec_pn_descramble(int16_t *soft, int n, uint16_t seed, int16_t max)
{
    uint16_t pr = (uint16_t)(seed << 4);
    int i;
    for (i = 0; i < n; i++) {
        pr = (uint16_t)(173u * pr + 13849u);
        if (pr & 0x8000u)
            soft[i] = (int16_t)(uint16_t)((uint16_t)max - (uint16_t)soft[i]);
    }
}
