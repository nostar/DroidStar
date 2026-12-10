/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_lcg_rand.h"

uint16_t util_lcg_rand(uint16_t seed)
{
    return (uint16_t)((173u * (uint32_t)seed + 13849u) & 0xFFFFu);
}
