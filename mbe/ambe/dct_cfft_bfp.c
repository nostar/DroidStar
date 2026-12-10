/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dct_cfft_bfp.h"
#include "dct_fft_bitrev.h"
#include "dct_fft_stage1_butterfly.h"
#include "dct_fft_stage2_butterfly.h"
#include "tab_cos_q15.h"

static int64_t asr64(int64_t v, int k)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> k) : -(int64_t)((uint64_t)(-(v + 1)) >> k) - 1;
}

static int exp40(int64_t v)
{
    int b = 38, n = 0;
    while (b >= 0 && !((v >> b) & 1)) { n++; b--; }
    return n - 8;
}

static int peak_exp(const int16_t *x, int n, int wide)
{
    int64_t p = (int64_t)1 << 24;
    int i;
    for (i = 0; i < n; i++) {
        int64_t e = (int64_t)x[2 * i] * x[2 * i] + (int64_t)x[2 * i + 1] * x[2 * i + 1];
        if (!wide && e > 0x7FFFFFFF) continue;
        if (e > p) p = e;
    }
    return exp40(p) - 1;
}

static int16_t out(int64_t v, int sh)
{
    uint64_t r = sh < 0 ? (uint64_t)asr64(v, -sh) : (uint64_t)v;
    return (int16_t)(uint16_t)((r >> 16) & 0xFFFFu);
}

static void radix2_stage(int16_t *x, int n, int L, int st, int sh)
{
    int g, k;
    for (g = 0; g < n / (2 * L); g++) {
        int16_t *a = x + 4 * L * g, *b = a + 2 * L;
        for (k = 0; k < L; k++) {
            int64_t c = tab_cos_q15[k * st], sn = tab_cos_q15[128 + k * st];
            int64_t br = b[2 * k], bi = b[2 * k + 1];
            int64_t ar = (int64_t)a[2 * k] * 65536, ai = (int64_t)a[2 * k + 1] * 65536;
            int64_t p = 2 * br * c - 2 * bi * sn;
            int64_t q = 2 * br * sn + 2 * bi * c;
            a[2 * k] = out(ar + p, sh);
            b[2 * k] = out(ar - p, sh);
            a[2 * k + 1] = out(ai + q, sh);
            b[2 * k + 1] = out(ai - q, sh);
        }
    }
}

int16_t dct_cfft_bfp(int16_t *x, int log2n, int16_t scale)
{
    int n = 1 << log2n, i, e, sh0, t, m, L, st;
    int total;
    int32_t pairs[128];

    e = peak_exp(x, n, 0);
    sh0 = e == -1 ? -2 : (e == 0 || e == 1) ? -1 : 0;

    for (i = 0; i < n; i++)
        pairs[i] = (int32_t)(((uint32_t)(uint16_t)x[2 * i] << 16) | (uint16_t)x[2 * i + 1]);
    dct_fft_bitrev(pairs, n);
    for (i = 0; i < n; i++) {
        x[2 * i] = (int16_t)(uint16_t)((uint32_t)pairs[i] >> 16);
        x[2 * i + 1] = (int16_t)(uint16_t)((uint32_t)pairs[i] & 0xFFFFu);
    }
    if (sh0 != 0) dct_fft_stage2_butterfly(x, n, sh0);
    else dct_fft_stage1_butterfly(x, n);

    total = sh0;
    t = e - 2;
    for (m = 1, L = 2, st = 128; m <= log2n - 1; m++, L *= 2, st /= 2) {
        int sh;
        if ((m & 1) == 0) t = peak_exp(x, n, 1);
        sh = t < 2 ? -1 : 0;
        radix2_stage(x, n, L, st, sh);
        total += sh;
        t -= 2;
    }
    return (int16_t)(uint16_t)((uint32_t)(uint16_t)scale - (uint32_t)total);
}
