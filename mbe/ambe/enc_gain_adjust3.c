/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_gain_adjust3.h"
#include "enc_log_gain_adjust.h"

const int ga3_woff[3] = { GA3_W0, GA3_W1, GA3_W2 };

static const int16_t LIMIT[3] = { -18432, -20480, -21504 };
static const int16_t CAP[3] = { 1152, 1024, 896 };
static const int16_t SLOPE[3] = { 17080, 12984, 8888 };

void enc_gain_adjust3_consts(int k, int16_t *limit, int16_t *cap, int16_t *slope)
{
    *limit = LIMIT[k];
    *cap = CAP[k];
    *slope = SLOPE[k];
}

int16_t enc_gain_adjust3_used2(int16_t t0)
{
    return (int16_t)(uint16_t)(((uint32_t)(uint16_t)t0 << 8) & 0xFFFFu);
}

void enc_gain_adjust3(int16_t w[GA3_NW], const int16_t lvl_m[5], const int16_t lvl_e[5],
                              const int16_t used[3], int16_t t0)
{
    int16_t used2 = enc_gain_adjust3_used2(t0);
    int k;
    for (k = 0; k < 3; k++)
        enc_log_gain_adjust(&w[ga3_woff[k]], lvl_m[2 * k], lvl_e[2 * k], LIMIT[k], CAP[k],
                                    used[k], used2, SLOPE[k]);
}
