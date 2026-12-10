/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_repeat_count_inc.h"

void dec_repeat_count_inc(uint16_t rec[DRC_WORDS])
{
    rec[DRC_REPEAT] = (uint16_t)(rec[DRC_REPEAT] + 1u);
}
