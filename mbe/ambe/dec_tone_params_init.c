/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_tone_params_init.h"
#include "util_tone_id_class.h"
#include "util_tone_amp_log2.h"

#define TONE_ID_DEFAULT 32
#define TONE_CLASS_INVALID 4

int16_t dec_tone_params_init(uint16_t st[DEC_TONE_WORDS], int16_t id, int16_t level)
{
    int16_t amp;
    if (util_tone_id_class(id) == TONE_CLASS_INVALID)
        id = TONE_ID_DEFAULT;
    st[DEC_TONE_ID] = (uint16_t)id;
    (void)util_tone_amp_log2(id, level, &amp);
    st[DEC_TONE_AMP] = (uint16_t)amp;
    return 16384;
}
