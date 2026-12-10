/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_harmonic_ifft.h"
#include "fix_band_max_norm.h"
#include "util_fill16.h"
#include "dct_rfft_inverse.h"
#include "tab_cos_q15.h"

#define LOG2N        8
#define SIN_OFFSET   384
#define HDR_BIAS     23

static int64_t w40(uint64_t u)
{
    u &= 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t lo32(int64_t v)
{
    return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu);
}

static int64_t asr(int64_t v, int n)
{
    if (n > 62) return v < 0 ? -1 : 0;
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

static int64_t sfts(int64_t v, int n)
{
    v = lo32(v);
    return n < 0 ? asr(v, -n) : w40((uint64_t)v << n);
}

static uint16_t hi16(int64_t v) { return (uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

static int32_t ac_op(int64_t v)
{
    uint32_t u = (uint32_t)(((uint64_t)v >> 16) & 0x1FFFFu);
    return (u & 0x10000u) ? (int32_t)u - 0x20000 : (int32_t)u;
}

static int table_index(int16_t ph, int16_t step, int16_t h)
{
    int64_t a0, a1, a3;
    uint16_t n;
    int neg;
    a1 = (int64_t)ph * 1024;
    a1 = w40((uint64_t)(a1 + sfts(2 * (int64_t)step * h, 9)));
    a0 = w40((uint64_t)(0x8000 + a1));
    n = hi16(sfts(a0, -9));
    a3 = (int64_t)(int16_t)n * 65536;
    a1 = lo32(a3) < 0 ? w40((uint64_t)(a3 + 65536)) : a3;
    a0 = w40((uint64_t)(a0 - sfts(a1, 9)));
    a0 = sfts(a0, 6);
    a0 = (int64_t)ac_op(a0) * 1024;
    neg = lo32(a0) < 0;
    if (neg) a0 = w40((uint64_t)-a0);
    a0 = w40((uint64_t)a0 & 0xFFFFFF0000ull);
    if (neg) a0 = w40((uint64_t)-a0);
    return (int)(hi16(a0) & 511u);
}

static int16_t scaled(int16_t a, int16_t c, int sh)
{
    int64_t p = 2 * (int64_t)a * c;
    if (sh > 31) sh = 31;
    if (sh < -32) sh = -32;
    return (int16_t)hi16(sfts(p, sh));
}

int16_t dec_harmonic_ifft(int16_t spec[DHI_N + 1], int16_t *blk_exp, const int16_t *amp,
                          const int16_t *phase, const int16_t *cls, int start, int end,
                          int16_t sel, int16_t step, int16_t exp_off)
{
    int16_t e, count = 0, hdr;
    int l, sh;
    (void)fix_band_max_norm(amp, cls, start, end, sel, &e);
    util_fill16((uint16_t *)spec, 0, DHI_N);
    sh = -(int)e;
    if (e == -32768) sh = -32768;
    for (l = start; l < end; l++) {
        int k;
        if (cls[l] != sel) continue;
        k = table_index(phase[l], step, (int16_t)(l + 1));
        spec[2 * (l + 1)] = scaled(amp[l], tab_cos_q15[k], sh);
        spec[2 * (l + 1) + 1] = scaled(amp[l], tab_cos_q15[(k + SIN_OFFSET) & 511], sh);
        count++;
    }
    hdr = (int16_t)(uint16_t)((uint32_t)(uint16_t)exp_off + (uint16_t)e + HDR_BIAS);
    *blk_exp = count <= 0 ? DHI_NONE_EXP : dct_rfft_inverse(spec, LOG2N, 0, hdr);
    spec[DHI_N] = spec[0];
    return count;
}
