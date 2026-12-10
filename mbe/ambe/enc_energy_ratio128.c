/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_energy_ratio128.h"
#include "fix_div_norm.h"

enum { RATIO_N = 128, RATIO_ZERO_M = 26843, RATIO_ZERO_E = -13 };

static int norm40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    unsigned sb = (unsigned)((u >> 39) & 1u);
    int n = 0, b;
    for (b = 38; b >= 0 && (unsigned)((u >> b) & 1u) == sb; b--) n++;
    return n;
}

static int32_t mant(int64_t v, int16_t *nexp)
{
    int sh;
    if (v == 0) { *nexp = (int16_t)0x8000; return 0; }
    sh = norm40(v) - 8;
    *nexp = (int16_t)-sh;
    return (int32_t)(sh >= 0 ? v * ((int64_t)1 << sh) : v >> -sh);
}

int16_t enc_energy_ratio128(const int32_t num[128], int16_t num_exp, const int32_t den[128],
                            int16_t den_exp, int16_t *e_out)
{
    int64_t sa = 0, sb = 0;
    int32_t ma, mb;
    int16_t na, nb, bm, be;
    int i;
    for (i = 0; i < RATIO_N; i++) sb += den[i];
    mb = mant(sb, &nb);
    be = (int16_t)(uint16_t)((uint32_t)(uint16_t)den_exp + (uint16_t)nb);
    bm = (int16_t)(uint16_t)((uint32_t)mb >> 16);
    if (bm == 0) {
        bm = RATIO_ZERO_M;
        be = RATIO_ZERO_E;
    }
    for (i = 0; i < RATIO_N; i++) sa += num[i];
    ma = mant(sa, &na);
    return fix_div_norm(ma, bm, (int16_t)(uint16_t)((uint32_t)(uint16_t)num_exp + (uint16_t)na), be, e_out);
}
