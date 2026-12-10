/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_one_minus_div.h"
#include "fix_div_norm.h"

int16_t fix_one_minus_div(int16_t num, int16_t e_num, int16_t den, int16_t e_den)
{
    int16_t q, e;
    int64_t v, r;
    int sh;
    if (den <= 0) return 32767;
    q = fix_div_norm((int32_t)num * 65536, den, e_num, e_den, &e);
    if (e > 0) return 0;
    sh = -e > 32 ? 32 : -e;
    v = (int64_t)q * 65536;
    v = v >= 0 ? v >> sh : -((-(v + 1)) >> sh) - 1;
    r = (int64_t)0x7FFF0000 - v;
    return (int16_t)(uint16_t)(((uint64_t)r >> 16) & 0xFFFFu);
}
