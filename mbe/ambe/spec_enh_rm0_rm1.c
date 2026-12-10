/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_enh_rm0_rm1.h"
#include "fix_dot_norm.h"
#include "tab_cos_q15.h"

static int64_t asr64(int64_t v, int n)
{
    if (n > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

static int64_t mant40(int64_t v, uint16_t *nexp)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    int lead = 0, b, e;
    if (v == 0) { *nexp = 0x8000; return 0; }
    for (b = 38; b >= 0 && ((u >> b) & 1u) == ((u >> 39) & 1u); b--) lead++;
    e = lead - 8;
    *nexp = (uint16_t)(-e);
    return e >= 0 ? v * ((int64_t)1 << e) : asr64(v, -e);
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

int spec_enh_rm0_rm1(const int16_t *amp, int n, int16_t amp_exp, int16_t f0,
                     int16_t *rm0_m, int16_t *rm0_e, int16_t *rm1_m, int16_t *rm1_e,
                     int16_t *cosl)
{
    int16_t e0;
    uint16_t e2 = (uint16_t)((uint16_t)amp_exp << 1), nexp;
    int k = 4 + (n > 16) + (n > 32), l;
    int64_t step = (int64_t)f0 * 64, phase = step, acc = 0, m;

    *rm0_m = hi16(fix_dot_norm(amp, amp, n, &e0));
    *rm0_e = (int16_t)(uint16_t)((uint16_t)e0 + e2);
    if (*rm0_m == 0) { *rm1_e = 0; *rm1_m = 0; return 0; }
    for (l = 0; l < n; l++) {
        int16_t c = tab_cos_q15[hi16(phase)];
        int16_t sq = hi16(2 * (int64_t)amp[l] * amp[l]);
        cosl[l] = c;
        acc += asr64(2 * (int64_t)c * sq, k);
        phase += step;
    }
    m = mant40(acc, &nexp);
    *rm1_e = (int16_t)(uint16_t)(e2 + nexp + (uint16_t)k);
    *rm1_m = hi16(m);
    if (*rm1_m == -32768) *rm1_m = -32767;
    return n > 0;
}
