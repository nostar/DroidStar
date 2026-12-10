/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_params_commit.h"
#include "clean.h"

int dec_params_commit(uint16_t q[QP_WORDS], const uint16_t p[DP_WORDS], int16_t force)
{
    int mode1 = p[DP_MODE] == 1, done = 0;
    q[QP_MODE] = p[DP_MODE];
    if (mode1) {
        q[QP_VUV] = p[DP_VUV];
        q[QP_VUV + 1] = p[DP_VUV + 1];
        q[QP_W43] = p[DP_W7];
    } else {
        q[QP_W43] = 0;
        q[QP_VUV] = 0;
        q[QP_VUV + 1] = 0;
    }
    if (mode1 || force != 0) {
        int16_t L = (int16_t)p[DP_L];
        int i;
        q[QP_L] = p[DP_L];
        q[QP_F0] = p[DP_F0];
        util_copy16(&q[QP_AMP], &p[DP_AMP], QP_NAMP);
        if (L < QP_NAMP)
            for (i = L; i < QP_NAMP; i++) q[QP_AMP + i] = p[L + 7];
        done = 1;
    }
    q[QP_REPEAT] = 0;
    return done;
}
