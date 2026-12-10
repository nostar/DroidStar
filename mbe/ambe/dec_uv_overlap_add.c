/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_uv_overlap_add.h"

#define MAX32 ((int64_t)0x7FFFFFFFll)
#define MIN32 (-(int64_t)0x80000000ll)

static int64_t sat32(int64_t v) { return v > MAX32 ? MAX32 : v < MIN32 ? MIN32 : v; }

static int64_t sfts_sat(int64_t v, int16_t t)
{
    int n = t > 31 ? 31 : t < -32 ? -32 : t;
    if (n < 0) return v >= 0 ? v >> -n : -((-(v + 1)) >> -n) - 1;
    if (v > (MAX32 >> n) || v < -((int64_t)1 << (31 - n))) return v > 0 ? MAX32 : MIN32;
    return v * ((int64_t)1 << n);
}

void dec_uv_overlap_add(int32_t *out, const int16_t *x, int16_t e, int n,
                        int16_t *hist, int16_t *e_prev, const int16_t *win)
{
    int16_t sc = (int16_t)(uint16_t)((uint16_t)e - 2u);
    int16_t sp = (int16_t)(uint16_t)((uint16_t)*e_prev - 2u);
    int i;
    for (i = 0; i < n; i++) {
        int64_t a = sfts_sat(sat32(2 * (int64_t)x[i] * win[i]), sc);
        int64_t b = sfts_sat(sat32(2 * (int64_t)hist[i] * win[n - i]), sp);
        out[i] = (int32_t)sat32((int64_t)out[i] + sat32(a + b));
    }
    for (i = 0; i < n; i++) hist[i] = x[n + i];
    for (i = n; i < DEC_UV_HIST; i++) hist[i] = 0;
    *e_prev = e;
}
