/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_input_hpf_gain.h"

static const uint16_t GAIN_LO = 15445;
static const int32_t GAIN_HI = 61780;

void enc_input_hpf_gain(int16_t *y, const int16_t *x, int32_t st[HPF_NSTATE], int n)
{
    int32_t v[ENC_INPUT_MAX];
    int i;
    if (n <= 0) return;
    for (i = 0; i < n; i++) v[i] = (int32_t)((uint32_t)(int32_t)x[i] << 14);
    util_hpf_iir32(v, v, st, n);
    for (i = 0; i < n; i++) {
        uint16_t lo = (uint16_t)((uint32_t)v[i] & 0xFFFFu);
        int16_t hi = (int16_t)(uint16_t)((uint32_t)v[i] >> 16);
        int64_t a = (((int64_t)lo * GAIN_LO) >> 14) + (int64_t)hi * GAIN_HI;
        a *= 4;
        if (a > INT32_MAX) a = INT32_MAX;
        if (a < INT32_MIN) a = INT32_MIN;
        a += 0x8000;
        y[i] = a > INT32_MAX ? 0x7FFF : (int16_t)(uint16_t)(((uint64_t)a >> 16) & 0xFFFFu);
    }
}
