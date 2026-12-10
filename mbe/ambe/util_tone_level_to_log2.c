/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_tone_level_to_log2.h"

int16_t util_tone_level_to_log2(int16_t level)
{
    int32_t l = level >= 4 ? 3 : (level < -60 ? -60 : level);
    int32_t acc = (29642 << 7) + 43542 * l;
    return (int16_t)(uint16_t)((uint32_t)((acc >> 7) - 2048) & 0xFFFFu);
}
