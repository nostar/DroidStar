/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_tone_id_class.h"

int util_tone_id_class(int16_t id)
{
    if (id < 5) return 4;
    if (id <= 122) return 0;
    if (id < 128) return 4;
    if (id < 144) return 1;
    if (id < 160) return 3;
    if (id < 164) return 2;
    return 4;
}
