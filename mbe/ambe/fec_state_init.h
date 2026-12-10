/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_STATE_INIT_H
#define CLEAN_FEC_STATE_INIT_H

#include <stdint.h>

enum fec_state_word {
    FEC_ST_RATE = 0,
    FEC_ST_THRESH = 1,
    FEC_ST_ERR0 = 2,
    FEC_ST_TOTAL = 3,
    FEC_ST_LIMIT_B = 4,
    FEC_ST_LIMIT_A = 5,
    FEC_ST_FLAGS = 8,
    FEC_ST_WORDS = 9
};

int16_t fec_state_init(uint16_t st[FEC_ST_WORDS]);

#endif
