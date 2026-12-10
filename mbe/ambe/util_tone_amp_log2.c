/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_tone_amp_log2.h"
#include "util_tone_id_class.h"
#include "util_tone_level_to_log2.h"

int16_t util_tone_amp_log2(int16_t id, int16_t level, int16_t *amp)
{
    int cls = util_tone_id_class(id);
    int16_t a;

    if (cls == 0) {
        *amp = util_tone_level_to_log2(level);
        return 1;
    }
    if (cls != 1 && cls != 2) {
        *amp = 0;
        return 0;
    }
    a = util_tone_level_to_log2(level);
    *amp = (int16_t)(uint16_t)((uint16_t)a - 2048u);
    return 1;
}
