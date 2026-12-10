/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "bits_pack_msb.h"

uint16_t bits_pack_msb(const uint16_t *w, int n)
{
    uint16_t acc = 0;
    int i;
    for (i = 0; i < n; i++) acc = (uint16_t)((uint16_t)(acc << 1) | w[i]);
    return acc;
}
