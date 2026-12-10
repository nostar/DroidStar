/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_params_copy.h"
#include "clean.h"

void dec_params_copy(uint16_t dst[DP_WORDS], const uint16_t src[DP_WORDS])
{
    dst[DP_MODE] = src[DP_MODE];
    dst[DP_W1] = src[DP_W1];
    dst[DP_L] = src[DP_L];
    dst[DP_VUV] = src[DP_VUV];
    dst[DP_VUV + 1] = src[DP_VUV + 1];
    dst[DP_F0] = src[DP_F0];
    dst[DP_W7] = src[DP_W7];
    dst[DP_W42] = src[DP_W42];
    dst[DP_PTR] = 0;
    dst[DP_PTR + 1] = 0;
    util_copy16(&dst[DP_AMP], &src[DP_AMP], DP_NAMP);
}
