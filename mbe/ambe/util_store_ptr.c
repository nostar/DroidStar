/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_store_ptr.h"

void util_store_ptr(uint16_t dst[2], uint32_t ptr)
{
    dst[0] = (uint16_t)((ptr >> 16) & 0x7Fu);
    dst[1] = (uint16_t)(ptr & 0xFFFFu);
}
