/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_index_to_f0_l.h"
#include "pitch_log2_to_f0_l.h"

int16_t pitch_index_to_f0_l(int16_t b0, int16_t scale, int16_t l_gain, int16_t *f0, int16_t *l)
{
    int16_t m = (int16_t)(uint16_t)(2u * (uint16_t)b0 + 1u);
    int32_t p = 22823 * (int32_t)m;
    int n = (int16_t)(uint16_t)(13u - (uint16_t)scale);
    uint32_t a, sum;
    int16_t x;
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n >= 0)
        a = (uint32_t)p << n;
    else if (n <= -31)
        a = p < 0 ? 0xFFFFFFFFu : 0u;
    else
        a = (uint32_t)(p >= 0 ? (p >> -n) : ~((~p) >> -n));
    sum = (uint32_t)23036 << 16;
    sum += a;
    x = (int16_t)(uint16_t)(sum >> 16);
    pitch_log2_to_f0_l(x, l_gain, f0, l);
    return x;
}
