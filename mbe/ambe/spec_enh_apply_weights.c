/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_enh_apply_weights.h"
#include "fix_shl_array.h"
#include "fix_sqrt_norm.h"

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

int spec_enh_apply_weights(int16_t *amp, int n, int16_t *amp_exp, const int16_t *cosl,
                           int16_t cross_m, int16_t cross_e, int16_t sum_m, int16_t sum_e)
{
    int k0 = (int16_t)n >> 3, l;
    int16_t E = (int16_t)(uint16_t)((uint16_t)(cross_e < sum_e ? sum_e : cross_e) + 1u);
    int64_t S, d;

    fix_shl_array(amp, amp, k0, -1);
    if (k0 < n) {
        S = sfts32((int64_t)sum_m * 65536, (int16_t)(uint16_t)((uint16_t)sum_e - (uint16_t)E));
        for (l = k0; l < n; l++) {
            int16_t e = 0, w;
            d = w40(S - sfts32(2 * (int64_t)cosl[l] * cross_m,
                               (int16_t)(uint16_t)((uint16_t)cross_e - (uint16_t)E)));
            if (lo32s(d) != 0) {
                int64_t x;
                e = E;
                d = fix_sqrt_norm((int32_t)d, &e);
                e = (int16_t)(uint16_t)((uint16_t)*amp_exp + (uint16_t)e);
                x = sfts32((int64_t)amp[l] * hi16(d), 1);
                if (x > INT32_MAX || x < INT32_MIN) return -1;
                d = fix_sqrt_norm((int32_t)x, &e);
                if (e >= 2) { w = 19661; goto apply; }
            }
            w = hi16(sfts32(d, (int16_t)(uint16_t)((uint16_t)e - 1u)));
            if (w >= 19661) w = 19661;
            else if (w < 8192) w = 8192;
        apply:
            amp[l] = hi16(2 * (int64_t)amp[l] * w);
        }
    }
    *amp_exp = (int16_t)(uint16_t)((uint16_t)*amp_exp + 1u);
    return 0;
}
