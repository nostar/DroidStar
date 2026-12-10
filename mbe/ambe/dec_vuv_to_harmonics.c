/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_vuv_to_harmonics.h"

void dec_vuv_to_harmonics(int16_t *out, uint16_t vuv, int16_t step, int n)
{
    int16_t tab[16];
    int32_t pos = 0;
    int i, k;
    for (k = 0; k < 8; k++)
        tab[2 * k] = tab[2 * k + 1] = (int16_t)((vuv >> (14 - 2 * k)) & 3);
    for (i = 0; i < n; i++) {
        int p, v;
        pos += 4 * (int32_t)step;
        p = pos >> 16;
        if (p > 15) p = 15;
        v = tab[p] | tab[p < 15 ? p + 1 : 15];
        out[i] = (int16_t)(v == 3 ? 1 : v);
    }
    for (i = n; i < DEC_VUV_HARM; i++) out[i] = 0;
}
