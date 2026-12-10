/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_state_init.h"
#include "util_lcg_rand.h"
#include "util_fill16.h"

int16_t dec_state_init(uint16_t st[DS_WORDS])
{
    uint16_t seed = 0;
    int i;

    util_fill16(st + DS_DBL0, 0, DS_DBL_N);
    util_fill16(st + DS_ZERO_A, 0, DS_ZERO_A_N);
    st[DS_DBL_B4] = 0;
    st[DS_DBL_B4 + 1] = 0;
    st[DS_W_B6] = 0;
    st[DS_W_B7] = 0;
    st[DS_W_B8] = 0;
    util_fill16(st + DS_ZERO_B, 0, DS_ZERO_B_N);
    st[DS_W_F1] = 0;
    util_fill16(st + DS_ZERO_C, 0, DS_ZERO_C_N);

    dec_params_init(st + DS_PARAMS_A);
    dec_params_init(st + DS_PARAMS_B);
    quant_params_init(st + DS_QPARAMS);

    for (i = 0; i < DS_NOISE_N; i++) {
        seed = util_lcg_rand(seed);
        st[DS_NOISE + i] = seed;
    }
    st[DS_SEED] = seed;
    util_fill16(st + DS_ZERO_D, 0, DS_ZERO_D_N);
    st[DS_W_3BB] = 0;

    st[DS_W_3BE] = 0;
    st[DS_W_3BF] = 0;
    st[DS_LEVEL] = 7316;
    st[DS_W_3C1] = 0;
    st[DS_W_3C2] = (uint16_t)-30;
    return dec_tone_params_init(st, 32, -10);
}
