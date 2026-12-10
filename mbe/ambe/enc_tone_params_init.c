/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_params_init.h"
#include "util_tone_id_class.h"
#include "util_tone_amp_log2.h"

int16_t enc_tone_params_init(int16_t id, int16_t level, int16_t *tone_id, int16_t *tone_amp)
{
    if (util_tone_id_class(id) == 4)
        id = 32;
    *tone_id = id;
    (void)util_tone_amp_log2(id, level, tone_amp);
    return 16384;
}
