/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_pair_power.h"
#include "fix_sum32_norm_log2n.h"

static int16_t align_hi(int32_t v, int16_t e, int16_t m)
{
    int n = (int16_t)(uint16_t)((uint16_t)e - (uint16_t)m);
    uint32_t r;
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n >= 0)
        r = (uint32_t)v << n;
    else
        r = (uint32_t)(int32_t)((int64_t)v >> -n);
    return (int16_t)(uint16_t)(r >> 16);
}

int16_t enc_tone_pair_power(const int32_t xa[ENC_TONE_PAIR_BINS],
                            const int32_t xb[ENC_TONE_PAIR_BINS],
                            int16_t exp0, int16_t *pa, int16_t *pb)
{
    int16_t ea = exp0, eb = exp0, m;
    int32_t sa = fix_sum32_norm_log2n(xa, ENC_TONE_PAIR_BINS, &ea);
    int32_t sb = fix_sum32_norm_log2n(xb, ENC_TONE_PAIR_BINS, &eb);
    m = ea > eb ? ea : eb;
    *pa = align_hi(sa, ea, m);
    *pb = align_hi(sb, eb, m);
    return m;
}
