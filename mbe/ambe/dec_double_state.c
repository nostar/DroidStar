/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_double_state.h"
#include "fix_div_norm.h"

static int32_t asr32(int32_t v, int n)
{
    int64_t w = v;
    return w >= 0 ? (int32_t)(w >> n) : (int32_t)(-((-(w + 1)) >> n) - 1);
}

static int norm32(int32_t x)
{
    uint32_t u;
    int n = 0;
    if (x == 0) return 0;
    u = x < 0 ? ~(uint32_t)x : (uint32_t)x;
    while (n < 31 && !(u & 0x40000000u)) { u <<= 1; n++; }
    return n;
}

static int16_t sat_dbl16(int16_t x)
{
    int32_t y = 2 * (int32_t)x;
    return (int16_t)(y > 32767 ? 32767 : y < -32768 ? -32768 : y);
}

int dec_double_state(int32_t *hist, int32_t *acc, int16_t v, int16_t *w3, int16_t *w2,
                             int32_t *out, int16_t *q_mant, int16_t *q_exp)
{
    int32_t a = *hist;
    int32_t h = (int32_t)(uint32_t)((uint32_t)a << 1);
    int32_t d = (int32_t)(uint32_t)((uint32_t)*acc - (uint32_t)a);
    int done = 0;
    if (h >= 0x10000) {
        int32_t num, den32;
        int e1, e2;
        h -= 0x10000;
        num = asr32(-h, 1);
        e1 = norm32(num);
        den32 = (int32_t)((uint32_t)(uint16_t)v << 16);
        e2 = norm32(den32);
        num = (int32_t)(uint32_t)((uint32_t)num << e1);
        den32 = (int32_t)(uint32_t)((uint32_t)den32 << e2);
        *q_mant = fix_div_norm(num, (int16_t)(uint16_t)((uint32_t)den32 >> 16),
                               (int16_t)(15 - e1), (int16_t)(-4 - e2), q_exp);
        done = 1;
    }
    *hist = h;
    *out = h;
    *w3 = sat_dbl16(*w3);
    *w2 = sat_dbl16(*w2);
    *acc = (int32_t)(uint32_t)(((uint32_t)d << 1) + (uint32_t)h);
    return done;
}
