/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_lin_interp_resample.h"
#include "fix_div_norm.h"

static int32_t mant16(int16_t x, int16_t *nexp)
{
    uint32_t v = (uint32_t)(uint16_t)x << 16;
    int k = 0;
    if (x == 0) { *nexp = (int16_t)-32768; return 0; }
    while (k < 15 && ((v ^ (v << 1)) & 0x80000000u) == 0) { v <<= 1; k++; }
    *nexp = (int16_t)-k;
    return (int32_t)v;
}

void util_lin_interp_resample(int16_t *y, int n, const int16_t *tab, int m)
{
    int16_t en, em, e, q, sh;
    int32_t mn = mant16((int16_t)n, &en), mm = mant16((int16_t)m, &em);
    uint32_t step, pos;
    int i;
    q = fix_div_norm(mm, (int16_t)(uint16_t)((uint32_t)mn >> 16), em, en, &e);
    sh = (int16_t)(uint16_t)((uint16_t)e - 15u);
    if (sh > 31) sh = 31;
    if (sh < -32) sh = -32;
    {
        int32_t v = (int32_t)((uint32_t)(uint16_t)q << 16);
        if (sh >= 0) step = (uint32_t)v << sh;
        else if (sh == -32) step = v < 0 ? 0xFFFFFFFFu : 0;
        else step = (uint32_t)(v >= 0 ? v >> -sh : ~(~v >> -sh));
    }
    y[0] = tab[0];
    pos = step;
    for (i = 1; i < n; i++) {
        int idx = (int16_t)(uint16_t)(pos >> 16);
        int32_t f = (int32_t)((pos & 0xFFFFu) >> 1);
        uint32_t acc = (uint32_t)(uint16_t)tab[idx] << 16;
        acc += (uint32_t)(2 * (int64_t)tab[idx + 1] * f);
        acc -= (uint32_t)(2 * (int64_t)tab[idx] * f);
        y[i] = (int16_t)(uint16_t)(acc >> 16);
        pos += step;
    }
    y[n] = tab[m];
}
