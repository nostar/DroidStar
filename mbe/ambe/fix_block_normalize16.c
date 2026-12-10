/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_block_normalize16.h"
#include "fix_block_exp16.h"
#include "fix_copy_shl16.h"

int16_t fix_block_normalize16(int16_t *y, const int16_t *x, int n, int16_t *expw)
{
    int16_t m;
    int16_t t = fix_block_exp16(x, n, &m);
    fix_copy_shl16(y, x, n, -t);
    *expw = (int16_t)(uint16_t)((uint16_t)*expw + (uint16_t)t);
    return t;
}
