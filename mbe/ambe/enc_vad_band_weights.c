/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_band_weights.h"
#include "fix_div_s_signed.h"

static int shift_count(int v)
{
    int16_t n = (int16_t)v;
    return n > 31 ? 31 : n < -32 ? -32 : n;
}

static int32_t sh32(int32_t v, int n)
{
    if (n >= 32) return 0;
    if (n >= 0) return (int32_t)((uint32_t)v << n);
    if (n <= -32) return v < 0 ? -1 : 0;
    return v >> -n;
}

static int32_t sat_add32(int32_t a, int32_t b)
{
    int64_t r = (int64_t)a + b;
    return r > INT32_MAX ? INT32_MAX : r < INT32_MIN ? INT32_MIN : (int32_t)r;
}

void enc_vad_band_weights(int16_t w[16], const int16_t x[16], const int16_t e[16])
{
    uint32_t s = 0;
    int32_t off32, sum = 0;
    int16_t off, hi, g;
    int i;
    for (i = 0; i < 16; i++)
        s += (uint32_t)sh32((int32_t)((uint32_t)(uint16_t)x[i] << 16), shift_count(e[i] - 9));
    hi = (int16_t)(uint16_t)(s >> 16);
    if (hi < -23040) hi = -23040;
    off = (int16_t)(hi + 10240);
    off32 = (int32_t)((uint32_t)(uint16_t)off << 16);
    for (i = 0; i < 16; i++) {
        int16_t nx = (int16_t)(uint16_t)(0x10000u - (uint16_t)x[i]);
        int32_t a1 = sh32((int32_t)((uint32_t)(uint16_t)nx << 16), shift_count(e[i] - 5));
        int32_t a2 = -(39320 * i) * 1024;
        int32_t v = sat_add32(sat_add32(a2, a1), off32);
        int16_t h = (int16_t)(v >> 16);
        if (h < 1024) h = 1024;
        else if (h > 10240) h = 10240;
        sum += h;
        w[i] = h;
    }
    g = (int16_t)(uint16_t)((uint64_t)fix_div_s_signed(0x03FFFFFF, (int16_t)(sum >> 4)) & 0xFFFFu);
    for (i = 0; i < 16; i++)
        w[i] = (int16_t)(((int32_t)w[i] * g * 2) >> 16);
}
