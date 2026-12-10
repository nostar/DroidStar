/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_pairmask_select.h"

#define ODD_BITS 0xAAAAAAAAull

uint16_t dec_pairmask_select(int64_t ac0, int64_t ac1, int16_t t0, int16_t t1)
{
    if (((uint64_t)ac0 & ODD_BITS) == 0) return 0;
    if (t0 <= 0 || ((uint64_t)ac1 & ODD_BITS) == 0)
        return (uint16_t)((int32_t)(int8_t)(uint8_t)((uint16_t)t1 & 0xFFu) * 128);
    return (uint16_t)((uint32_t)((int32_t)t0 - 256 * (int32_t)t1) & 0xFFFFu);
}
