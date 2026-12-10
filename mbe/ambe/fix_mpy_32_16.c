/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "clean.h"

int32_t fix_mpy_32_16(int32_t a, int16_t n)
{
    return (int32_t)((uint32_t)a * (uint32_t)(int32_t)n);
}
