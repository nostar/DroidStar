/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fix_bfp_32to16.h"
#include "fix_block_norm32.h"
#include "fix_round_shl_array.h"

int16_t fix_bfp_32to16(int16_t *y, const int32_t *x, int n, int16_t *expw)
{
    int32_t mant;
    int16_t t = fix_block_norm32(x, n, &mant);
    fix_round_shl_array(y, x, n, -t);
    *expw = (int16_t)(uint16_t)((uint16_t)*expw + (uint16_t)t);
    return t;
}
