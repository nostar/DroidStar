/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_log2_to_linear.h"
#include "fix_pow2.h"
#include "util_fill16.h"

#define MAX32 ((int64_t)0x7FFFFFFFll)
#define MIN32 (-(int64_t)0x80000000ll)

static int64_t asr(int64_t v, int n)
{
    if (n > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? v >> n : -((-(v + 1)) >> n) - 1;
}

static int16_t st_hi_rnd_sat(int64_t v, int n)
{
    int over = 0;
    if (n < 0) v = asr(v, -n);
    else if (n > 0) {
        if (v > (MAX32 >> n) || v < -(((int64_t)1 << 31) >> n)) over = 1;
        if (!over) v = v * ((int64_t)1 << n);
    }
    if (!over) v += 0x8000;
    if (!over && (v > MAX32 || v < MIN32)) over = 1;
    if (over) return v > 0 ? 0x7FFF : (int16_t)-0x8000;
    return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu);
}

void spec_log2_to_linear(int16_t x[SPEC_L2L_N], int n, int16_t *exp_out)
{
    int16_t mx = -32768, e_blk;
    int i;
    for (i = 0; i < n; i++) {
        int16_t v = x[i] > -30719 ? x[i] : -30719;
        x[i] = v < 30719 ? v : 30719;
        if (x[i] > mx) mx = x[i];
    }
    e_blk = (int16_t)((mx >= 0 ? mx >> 11 : -((-(mx + 1)) >> 11) - 1) + 1);
    for (i = 0; i < n; i++) {
        int16_t e;
        int64_t m = fix_pow2((int32_t)x[i] * 32, &e);
        int16_t sh = (int16_t)(uint16_t)((uint16_t)e - (uint16_t)e_blk);
        x[i] = st_hi_rnd_sat(m, sh > 31 ? 31 : sh < -32 ? -32 : sh);
    }
    if (n < SPEC_L2L_N) util_fill16((uint16_t *)&x[n], 0, SPEC_L2L_N - n);
    *exp_out = (int16_t)(e_blk - 15);
}
