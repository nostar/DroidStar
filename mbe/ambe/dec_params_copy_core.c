/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_params_copy_core.h"
#include "clean.h"

void dec_params_copy_core(uint16_t dst[DP_WORDS], const uint16_t src[DP_WORDS])
{
    dst[DP_MODE] = src[DP_MODE];
    dst[DP_W1] = src[DP_W1];
    dst[DP_L] = src[DP_L];
    dst[DP_VUV] = src[DP_VUV];
    dst[DP_VUV + 1] = src[DP_VUV + 1];
    dst[DP_F0] = src[DP_F0];
    dst[DP_W7] = src[DP_W7];
    util_copy16(&dst[DP_AMP], &src[DP_AMP], DP_NAMP);
}
