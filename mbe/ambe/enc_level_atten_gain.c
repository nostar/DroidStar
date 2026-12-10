/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_level_atten_gain.h"
#include "fix_pow2.h"
#include "fix_float_lt.h"

enum { ATT_KNEE = 4608, ATT_K_HI = 43712, ATT_K_LO = 683, ATT_FLOOR_M = 20971, ATT_FLOOR_E = -6 };

static int norm40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sb = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sb; b--) n++;
    return n;
}

static int64_t sext40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - (int64_t)0x10000000000ll : (int64_t)u;
}

int16_t enc_level_atten_gain(int16_t *gain_m, int16_t sel, int16_t a0, int16_t a1, int16_t b0, int16_t b1)
{
    int64_t l, d, m;
    int32_t x;
    int16_t e, n, hi, gm, ge;
    uint32_t lo;
    int sh;
    l = (int64_t)((int32_t)a0 + a1) * 32768;
    if (sel > 0) {
        uint32_t w = (uint32_t)(((int64_t)b0 + b1) * 65536 - ((int64_t)((int32_t)a0 + a1) * 16384));
        l = (int64_t)(int32_t)w * 2;
    }
    d = l - ((int64_t)ATT_KNEE << 16);
    if ((int32_t)(uint32_t)d >= 0) {
        *gain_m = 16384;
        return 1;
    }
    hi = (int16_t)(uint16_t)((uint64_t)d >> 16);
    lo = (uint32_t)((uint64_t)d & 0xFFFFu);
    x = (int32_t)((int64_t)ATT_K_HI * hi + (int32_t)((ATT_K_LO * lo) >> 10)) >> 9;
    m = fix_pow2(x, &e);
    if (m == 0) {
        n = (int16_t)0x8000;
    } else {
        sh = norm40(m) - 8;
        n = (int16_t)-sh;
        m = sh >= 0 ? sext40((uint64_t)m << sh) : (m >> -sh);
    }
    gm = (int16_t)(uint16_t)((uint64_t)m >> 16);
    ge = (int16_t)(uint16_t)((uint32_t)(uint16_t)n + (uint16_t)e);
    if (fix_float_lt(gm, ge, ATT_FLOOR_M, ATT_FLOOR_E)) {
        gm = ATT_FLOOR_M;
        ge = ATT_FLOOR_E;
    }
    *gain_m = gm;
    return ge;
}
