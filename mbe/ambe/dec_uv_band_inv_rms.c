/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_uv_band_inv_rms.h"
#include "fix_dot_norm.h"
#include "fix_sqrt_norm.h"

#define SQRT_C2 0x283F
#define SQRT_C3 0x5A82

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
}

void dec_uv_band_inv_rms(const int16_t *x, int n, int16_t *mant, int16_t *exp)
{
    int16_t ed, dh, nexp = 0, e, ee;
    int32_t energy = fix_dot_norm(x, x, 2 * n, &ed);
    uint32_t v = (uint32_t)(uint16_t)n << 16;
    int64_t num, acc, sub;
    uint16_t q;
    int i;
    dh = (int16_t)(uint16_t)((uint32_t)energy >> 16);
    while (((v ^ (v << 1)) & 0x80000000u) == 0) { v <<= 1; nexp--; }
    num = (int32_t)v;
    e = (int16_t)(uint16_t)(15u + (uint16_t)nexp);
    if (!((int16_t)(uint16_t)(v >> 16) < dh)) { num >>= 1; e = (int16_t)(uint16_t)((uint16_t)e + 1u); }

    sub = (int64_t)(int16_t)(uint16_t)(dh < 0 ? -(int32_t)dh : dh) * 32768;
    acc = num >> 1;
    for (i = 0; i < 16; i++) {
        uint64_t du = (uint64_t)(acc - sub) & 0xFFFFFFFFFFull;
        acc = (du & 0x8000000000ull) ? w40((uint64_t)acc << 1) : w40((du << 1) + 1u);
    }
    if (dh < 0) acc = w40((uint64_t)-acc);
    q = (uint16_t)((uint64_t)acc & 0xFFFFu);
    ee = (int16_t)(uint16_t)((uint16_t)e - (uint16_t)ed);
    if (q != 0) {
        int64_t r = fix_sqrt_norm((int32_t)((uint32_t)q << 16), &ee);
        *mant = (int16_t)(uint16_t)(((uint64_t)r >> 16) & 0xFFFFu);
    } else {
        int32_t r = SQRT_C2;
        if ((uint16_t)ee & 1u)
            r = (int32_t)(((int64_t)SQRT_C3 * SQRT_C2 * 2 + 0x8000) >> 16);
        *mant = (int16_t)r;
        ee = (int16_t)(uint16_t)((uint16_t)ee + 1u);
        ee = (int16_t)(ee < 0 ? -((-(ee + 1)) >> 1) - 1 : ee >> 1);
    }
    *exp = ee;
}
