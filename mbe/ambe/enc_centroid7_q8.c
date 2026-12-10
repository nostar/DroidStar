/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_centroid7_q8.h"
#include "fix_div_norm.h"

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

static int64_t s32(int64_t v)
{
    return (int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu);
}

int16_t enc_centroid7_q8(const int32_t w[CENTROID_TAPS], int16_t den, int16_t e_num, int16_t e_den)
{
    int64_t two6, two7, sum;
    int32_t num, v;
    int16_t q, e;
    int n, k;
    if (den == 0) return CENTROID_NONE;
    two6 = 2 * (int64_t)w[5];
    two7 = 2 * (int64_t)w[6];
    sum = (int64_t)w[0] + 2 * (int64_t)w[1] + 3 * (int64_t)w[2] + 4 * (int64_t)w[3] + 5 * (int64_t)w[4]
        + 2 * s32(two6) + two6 + (int64_t)w[6] + 2 * s32(two7) + two7;
    num = (int32_t)s32(sum);
    n = norm32(num);
    num = (int32_t)((uint32_t)num << n);
    q = fix_div_norm(num, den, (int16_t)(uint16_t)((uint32_t)(uint16_t)e_num - (uint32_t)n), e_den, &e);
    k = (int16_t)(uint16_t)((uint32_t)(uint16_t)e - 7u);
    if (k > 31) k = 31;
    if (k < -32) k = -32;
    v = (int32_t)((uint32_t)(uint16_t)q << 16);
    if (k >= 0) v = (int32_t)(uint32_t)((uint64_t)(uint32_t)v << k);
    else v = (int32_t)(-k == 32 ? (v < 0 ? -1 : 0) : (v >> -k));
    return (int16_t)((uint32_t)v >> 16);
}
