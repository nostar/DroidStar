/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_init.h"

int16_t fec_init(uint16_t st[FEC_ST_WORDS])
{
    return fec_state_init(st);
}
