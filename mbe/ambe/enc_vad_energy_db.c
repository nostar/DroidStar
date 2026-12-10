/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_energy_db.h"
#include "fix_div_norm.h"
#include "fix_log2.h"

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> 30) & 1u) == ((u >> 31) & 1u)) { u <<= 1; n++; }
    return n;
}

int16_t enc_vad_energy_db(const int32_t band[16], int16_t e_num, int16_t den)
{
    int32_t sum = band[0] >> 5, d, num, l, p;
    int16_t q, e;
    int k1, k2, k, sh, i;
    uint32_t r;
    for (i = 1; i < 16; i++) sum += band[i] >> 4;
    k1 = norm32(sum);
    num = (int32_t)((uint32_t)sum << k1);
    d = (int32_t)((uint32_t)(uint16_t)den << 16);
    k2 = norm32(d);
    d = (int32_t)((uint32_t)d << k2);
    q = fix_div_norm(num, (int16_t)(d >> 16), (int16_t)(e_num - k1 + 5), (int16_t)(15 - k2), &e);
    if (q == 0 || e < -31) return -23039;
    l = (int32_t)(uint32_t)((uint64_t)fix_log2(q, e) & 0xFFFFFFFFu);
    k = norm32(l);
    l = (int32_t)((uint32_t)l << k);
    p = (int32_t)(l >> 16) * 49320;
    sh = 10 - k;
    r = sh >= 0 ? (uint32_t)p << sh : (uint32_t)(p >> -sh);
    r += (uint32_t)19359 << 12;
    return (int16_t)(uint16_t)((r + 0x8000u) >> 16);
}
