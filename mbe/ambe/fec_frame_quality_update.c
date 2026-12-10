/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_frame_quality_update.h"
#include "fix_div_s_signed.h"

static int64_t asr64(int64_t v, int n)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

static uint16_t threshold(int16_t base, int16_t limit)
{
    uint32_t a = (uint32_t)(uint16_t)base << 16;
    uint32_t b = (uint32_t)(int32_t)(328 * (int32_t)limit) << 15;
    return (uint16_t)((a + b) >> 16);
}

int16_t fec_quality_soft_bound(int softness, int16_t limit_b)
{
    int64_t m = (int16_t)(uint16_t)(((uint32_t)1 << softness) - 1u);
    uint32_t p = (uint32_t)((uint64_t)(m * limit_b) & 0x1FFFFu);
    int64_t p17 = (p & 0x10000u) ? (int64_t)p - 0x20000 : (int64_t)p;
    return (int16_t)(uint16_t)((uint64_t)(m * p17) & 0xFFFFu);
}

void fec_frame_quality_update(uint16_t st[FEC_ST_WORDS], const int16_t cnt[FEC_NCOUNTS],
                              int16_t metric, int softness)
{
    uint16_t total = 0, flags = 0, thr;
    int16_t q, rate, e0 = cnt[0], total_s, limit_a, base, limit;
    int64_t acc;
    int i;

    st[FEC_ST_ERR0] = (uint16_t)metric;
    for (i = 0; i < FEC_NCOUNTS; i++) total = (uint16_t)(total + (uint16_t)cnt[i]);
    st[FEC_ST_TOTAL] = total;
    total_s = (int16_t)total;

    q = (int16_t)(uint16_t)((uint64_t)fix_div_s_signed((int32_t)total_s * 65536, 48) & 0xFFFFu);
    acc = asr64((int64_t)q * 41944, 6) + (int64_t)(int16_t)st[FEC_ST_RATE] * 64880;
    rate = (int16_t)(uint16_t)(((uint64_t)acc >> 16) & 0xFFFFu);
    st[FEC_ST_RATE] = (uint16_t)rate;

    if (softness < 2) {
        limit_a = (int16_t)st[FEC_ST_LIMIT_A];
        if (e0 >= 4 || (e0 >= 2 && !(total_s < limit_a))) flags |= FEC_FLAG_REPEAT;
        base = 983;
        limit = limit_a;
    } else {
        limit = (int16_t)st[FEC_ST_LIMIT_B];
        if (e0 >= 2 && !((int16_t)st[FEC_ST_ERR0] < fec_quality_soft_bound(softness, limit))
            && !(total_s < (int16_t)st[FEC_ST_LIMIT_A]))
            flags |= FEC_FLAG_REPEAT;
        base = 1638;
    }
    thr = threshold(base, limit);
    st[FEC_ST_THRESH] = (uint16_t)asr64((int16_t)thr, 1);
    if (!((int16_t)thr >= rate)) flags |= FEC_FLAG_MUTE;
    st[FEC_ST_FLAGS] = flags;
}
