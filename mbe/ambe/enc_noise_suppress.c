/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_noise_suppress.h"
#include "enc_ns_spec_mix.h"
#include "enc_ns_spec_sub_gain.h"
#include "enc_ns_smooth_gain_3x3.h"
#include "enc_ns_gain_floor_blend.h"
#include "enc_ns_log_gain.h"

static int16_t band_bits(int16_t j, int16_t t1)
{
    int n = (int16_t)(uint16_t)((uint16_t)j - (uint16_t)t1 + 2u);
    uint16_t lo;
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    lo = n >= 0 ? (uint16_t)(n < 16 ? (15u << n) & 0xFFFFu : 0u) : (uint16_t)(15 >> (-n > 4 ? 4 : -n));
    return (int16_t)((int16_t)lo >> 2);
}

int enc_noise_suppress_reads_a1(int16_t j, int16_t t1, uint16_t mask)
{
    return ((uint16_t)band_bits(j, t1) & mask) == 0;
}

int enc_noise_suppress_log_range(int16_t w, int16_t count, int *lo, int *hi)
{
    int16_t idx[0x8000];
    int k;
    if (count <= 0) return 0;
    enc_ns_log_gain_index(idx, w, count);
    *lo = *hi = idx[0];
    for (k = 1; k < count; k++) {
        if (idx[k] < *lo) *lo = idx[k];
        if (idx[k] > *hi) *hi = idx[k];
    }
    return 1;
}

void enc_noise_suppress(int16_t st[ENS_WORDS], int16_t j, int16_t a1, int16_t a2, int16_t a3, uint16_t mask,
                        int16_t t1, uint32_t cmode, int do_log, int16_t *logs, int16_t w, int16_t count)
{
    int16_t g[ENS_GAINS] = { 0 };
    int16_t bits = band_bits(j, t1), lvl = (int16_t)(((int32_t)a2 + a3) >> 1), *noise = st + ENS_NOISE + 32 * (2 - j);
    int16_t e_n = st[ENS_NOISE_EXP + 2 - j], blend;
    int sum = 0, mix = (cmode & 0x55555555u) == 0;
    int32_t v;
    if (((uint16_t)bits & mask) == 0) sum = (int16_t)(((int32_t)a1 + a2) >> 1) < -2048;
    st[ENS_SPEC_EXP] = enc_ns_spec_mix(st + ENS_SPEC, noise, st[ENS_SPEC_EXP], e_n, sum, mix);
    enc_ns_spec_sub_gain(g, st + ENS_SPEC, noise, cmode, st[ENS_SPEC_EXP], e_n);
    enc_ns_smooth_gain_3x3(g, st + ENS_HIST1, st + ENS_HIST2);
    v = -4 * (int32_t)lvl;
    blend = (int16_t)(v < 0 ? 0 : v > 16384 ? 16384 : v);
    if (((uint16_t)bits & mask) == 0) {
        int64_t p = (int64_t)st[ENS_GAIN] * 62860;
        st[ENS_GAIN] = (int16_t)(uint16_t)(((uint64_t)p >> 16) & 0xFFFFu);
    } else if (((uint16_t)(bits >> 1) & mask) != 0) {
        int64_t p = (int64_t)st[ENS_GAIN] * 34222;
        st[ENS_GAIN] = (int16_t)(uint16_t)(((uint64_t)p >> 15) & 0xFFFFu);
    }
    if (st[ENS_GAIN] > 8192) st[ENS_GAIN] = 8192;
    if (st[ENS_GAIN] < 4096) st[ENS_GAIN] = 4096;
    enc_ns_gain_floor_blend(g, st[ENS_GAIN], blend, cmode);
    if (do_log && count > 0) enc_ns_log_gain(logs, g, w, count, cmode);
}
