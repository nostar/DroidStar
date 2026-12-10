/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_REPEAT_COUNT_INC_H
#define CLEAN_DEC_REPEAT_COUNT_INC_H

#include <stdint.h>

enum dec_repeat_word {
    DRC_REPEAT = 0x46,
    DRC_WORDS  = 0x47
};

void dec_repeat_count_inc(uint16_t rec[DRC_WORDS]);

#endif
