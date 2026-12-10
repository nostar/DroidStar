/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_mean16.h"
#include "util_sum16.h"
#include "fix_div_s_l.h"

int16_t util_mean16(const int16_t *x, int n)
{
    int64_t q = fix_div_s_l(util_sum16(x, n), (int16_t)n);
    return (int16_t)(uint16_t)((uint64_t)q & 0xFFFFu);
}
