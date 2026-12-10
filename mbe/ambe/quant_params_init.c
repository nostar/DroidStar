/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_params_init.h"
#include "util_fill16.h"

void quant_params_init(uint16_t q[QP_WORDS])
{
    q[QP_MODE] = 1;
    q[QP_L] = 14;
    q[QP_W4] = (uint16_t)-1;
    q[QP_W2] = 24596;
    q[QP_W3] = (uint16_t)-1;
    q[QP_F0] = 16384;
    q[QP_W9] = 0;
    q[QP_W43] = 0;
    q[QP_VUV] = 0;
    q[QP_VUV + 1] = 0;
    util_fill16(&q[QP_AMP], 0, QP_NAMP);
    q[QP_W42] = 13107;
    q[QP_W44] = 0;
    q[QP_W45] = 14336;
    q[QP_REPEAT] = 0;
}
