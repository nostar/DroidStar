/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_spec_hf_scale.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)(u - 0x8000000000ull) - (int64_t)0x8000000000ll : (int64_t)u;
}
static int64_t asr64(int64_t v, int n)
{
    if (n > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}
static int64_t lo32s(int64_t v) { return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu); }
static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }
static int64_t sfts32(int64_t v, int n)
{
    v = lo32s(v);
    if (n < -32) n = -32;
    if (n > 31) n = 31;
    return n < 0 ? asr64(v, -n) : w40((int64_t)((uint64_t)v << n));
}
static int exp40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    int n = 0, b;
    if (v == 0) return 0;
    for (b = 38; b >= 0 && ((u >> b) & 1u) == ((u >> 39) & 1u); b--) n++;
    return n - 8;
}

int dec_spec_hf_scale(uint16_t p[DP_WORDS])
{
    int16_t m[DP_NAMP], e[DP_NAMP], x, emax;
    int L = (int16_t)p[DP_L], l;
    int16_t f0 = (int16_t)p[DP_F0], e0 = (int16_t)p[DP_W42];

    if (L < 1 || L > DP_NAMP) return -1;
    for (l = 0; l < L; l++) { m[l] = (int16_t)p[DP_AMP + l]; e[l] = e0; }

    x = hi16(sfts32(2 * (int64_t)L * f0, 12));
    if (x >= 19662) {
        int64_t step = asr64(lo32s((int64_t)f0 * 65536), 3);
        l = L - 1;
        do {
            int16_t g;
            int64_t prod;
            int ex;
            if (l < 0) return -1;
            g = (int16_t)(uint16_t)((uint64_t)asr64(lo32s(27307 * (int64_t)x), 15) & 0xFFFFu);
            prod = 2 * (int64_t)m[l] * g;
            ex = exp40(prod);
            m[l] = hi16(sfts32(prod, ex));
            e[l] = (int16_t)(uint16_t)((uint16_t)e0 - (uint16_t)ex + 1u);
            x = hi16(w40((int64_t)x * 65536 - step));
            l--;
        } while (x >= 19662);
    }
    emax = e[0];
    for (l = 1; l < L; l++) if (e[l] > emax) emax = e[l];
    for (l = 0; l < L; l++)
        p[DP_AMP + l] = (uint16_t)hi16(sfts32((int64_t)m[l] * 65536,
                                              (int16_t)(uint16_t)((uint16_t)e[l] - (uint16_t)emax)));
    p[DP_W42] = (uint16_t)emax;
    return 0;
}
