/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_float_smooth.h"

static int64_t asr64(int64_t v, int n)
{
    if (n > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

void dec_float_smooth(int16_t *m, int16_t *e, int16_t t, int16_t et)
{
    int32_t E = *e > et ? *e : et;
    int sh_old = (int)(E - *e), sh_new = (int)(E - et) + 4;
    int64_t acc, mant;
    int lead = 0, b, ex;
    uint64_t u;

    if (sh_old > 32) sh_old = 32;
    if (sh_new > 32) sh_new = 32;
    acc = asr64((int64_t)*m * 62260, sh_old) + asr64((int64_t)t * 52428, sh_new);

    if (acc == 0) { *m = 0x7FFF; *e = -17; return; }
    u = (uint64_t)acc & 0xFFFFFFFFFFull;
    for (b = 38; b >= 0 && ((u >> b) & 1u) == ((u >> 39) & 1u); b--) lead++;
    ex = lead - 8;
    mant = ex >= 0 ? acc * ((int64_t)1 << ex) : asr64(acc, -ex);
    E = (int16_t)(uint16_t)((uint16_t)E - (uint16_t)ex);
    if (E <= -17) { *m = 0x7FFF; *e = -17; return; }
    *m = (int16_t)(uint16_t)(((uint64_t)mant >> 16) & 0xFFFFu);
    *e = (int16_t)E;
}
