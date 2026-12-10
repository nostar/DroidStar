/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_uv_spectrum_shape.h"
#include "fix_masked_max_norm.h"
#include "fix_sqrt_norm.h"
#include "util_fill16.h"
#include "dec_uv_band_inv_rms.h"
#include "fix_vec_mult_shift.h"

static int32_t s32(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (int32_t)(u >= 0x80000000u ? (int64_t)u - 0x100000000ll : (int64_t)u);
}

static int32_t asr32(int32_t v, int n)
{
    if (n <= 0) return v;
    if (n > 31) return v < 0 ? -1 : 0;
    return v >= 0 ? (int32_t)((uint32_t)v >> n) : -(int32_t)((uint32_t)(-(v + 1)) >> n) - 1;
}

static int16_t hi16(int64_t v)
{
    return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu);
}

static int16_t w16(int32_t v)
{
    return (int16_t)(uint16_t)((uint32_t)v & 0xFFFFu);
}

void dec_uv_band_edges(int16_t *hi, int16_t f0, int16_t n_fft, int L)
{
    int32_t d = asr32(s32(2 * (int64_t)f0 * n_fft), 4);
    uint32_t pos = (uint32_t)asr32(s32(65536 + (int64_t)d), 1);
    int l;
    hi[0] = (int16_t)(uint16_t)(pos >> 16);
    for (l = 0; l < L; l++) {
        pos += (uint32_t)d;
        hi[l + 1] = (int16_t)(uint16_t)(pos >> 16);
    }
}

static int zero(int16_t *spec, int nspec, int at, int n)
{
    if (n <= 0) return 0;
    if (at < 0 || at + n > nspec) return -1;
    util_fill16((uint16_t *)spec + at, 0, n);
    return 0;
}

int dec_uv_spectrum_shape(int16_t *spec, int nspec, const uint16_t p[DP_WORDS], const int16_t *flags,
                          int16_t n_fft, int16_t gain, int16_t k, uint16_t *count_word, int16_t *nuv)
{
    const int16_t *amp = (const int16_t *)&p[DP_AMP];
    int mode2 = (int16_t)p[DP_MODE] == 2, L = (int16_t)p[DP_L], l, at;
    int16_t hi[DUSS_MAX_L + 1], e_max, e, e13, scale, count = 0, nsh, half;
    int64_t r;
    int32_t g2;

    if (L < 1 || L > DUSS_MAX_L) return -1;

    (void)fix_masked_max_norm(amp, flags, L, &e_max);

    e = 17;
    if (!mode2) {
        r = fix_sqrt_norm((int32_t)w16(L * (int32_t)k) * 34486, &e);
        scale = hi16(r);
    } else {
        r = fix_sqrt_norm((int32_t)L * 34486, &e);
        e = w16(e + (int16_t)*count_word + 1);
        scale = hi16((int64_t)hi16(r) * 45044);
    }

    dec_uv_band_edges(hi, (int16_t)p[DP_F0], n_fft, L);
    if (hi[0] < 0 || hi[L] > 16383) return -1;
    for (l = 0; l < L; l++)
        if (hi[l + 1] < hi[l]) return -1;
    e13 = w16(e_max + e + 2);
    at = 2 * hi[0];
    if (zero(spec, nspec, 0, at)) return -1;

    nsh = w16(-(int32_t)e_max);
    for (l = 0; l < L; l++) {
        int n = 2 * (hi[l + 1] - hi[l]);
        if (flags[l] != 0) {
            if (zero(spec, nspec, at, n)) return -1;
        } else {
            int16_t mant, ex, s1, s0, g, sh;
            int32_t v;
            if (at + n + 1 > nspec) return -1;
            if (!mode2) {
                if (n < 2) return -1;
                dec_uv_band_inv_rms(spec + at, n / 2, &mant, &ex);
                s1 = hi16(s32(2 * (int64_t)mant * scale));
                s0 = w16(e + ex);
            } else {
                s1 = scale;
                s0 = e;
            }
            v = s32(2 * (int64_t)amp[l] * s1);
            {
                int c = nsh > 31 ? 31 : nsh < -32 ? -32 : nsh;
                g = c < 0 ? hi16(asr32(v, -c)) : hi16((int64_t)((uint64_t)(uint32_t)v << c));
            }
            sh = w16(w16(e_max + s0) - e13);
            if (n >= 1 && (sh < -32 || sh > 31)) return -1;
            fix_vec_mult_shift(spec + at, spec + at, n, g, sh);
            count = w16(count + 1);
        }
        at += n;
    }

    half = w16(n_fft >> 1);
    {
        int16_t a = w16(half - hi[L]), b = w16(half - 121), m = a > b ? a : b;
        int16_t t = w16(2 * m);
        if (t > 0 && zero(spec, nspec, (uint16_t)(n_fft - t) >= 0x8000u ? -1 : (int)(uint16_t)(n_fft - t), t))
            return -1;
    }
    g2 = asr32(s32(2 * (int64_t)gain * n_fft), 20);
    if (zero(spec, nspec, 0, w16(2 * g2))) return -1;
    *count_word = (uint16_t)w16(e13 + (int16_t)p[DP_W42]);
    *nuv = count;
    return 0;
}
