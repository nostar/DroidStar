/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_state_init.h"

int16_t fec_state_init(uint16_t st[FEC_ST_WORDS])
{
    st[FEC_ST_RATE] = 0;
    st[FEC_ST_THRESH] = 0;
    st[FEC_ST_ERR0] = 0;
    st[FEC_ST_TOTAL] = 0;
    st[FEC_ST_FLAGS] = 0;
    st[FEC_ST_LIMIT_A] = 8;
    st[FEC_ST_LIMIT_B] = 10;
    return 0;
}
