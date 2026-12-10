/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_dtx_state_reset.h"

enum { DTX_RESET_FLAGS = 0x000C, DTX_LEVEL_SUM_INIT = 0xFA000 };

int16_t enc_dtx_state_reset(uint16_t flags, int32_t *level_sum)
{
    if (!(flags & DTX_RESET_FLAGS)) return 0;
    *level_sum = DTX_LEVEL_SUM_INIT;
    return 1024;
}
