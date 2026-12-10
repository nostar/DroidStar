/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_params_init.h"
#include "util_fill16.h"

void dec_params_init(uint16_t p[DP_WORDS])
{
    p[DP_MODE] = 2;
    p[DP_W1] = 255;
    p[DP_L] = 14;
    p[DP_VUV] = 0;
    p[DP_VUV + 1] = 0;
    p[DP_F0] = 16384;
    p[DP_W7] = 0;
    util_fill16(&p[DP_AMP], 26214, DP_NAMP);
    p[DP_PTR] = 0;
    p[DP_PTR + 1] = 0;
    p[DP_W42] = (uint16_t)-18;
}
