/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_STATE_INIT_H
#define CLEAN_ENC_STATE_INIT_H

#include <stdint.h>

enum enc_state_word {
    ENC_ST_BLK_00C  = 0x00c,
    ENC_ST_BLK_37C  = 0x37c,
    ENC_ST_VAD      = 0x3bc,
    ENC_ST_W3E2     = 0x3e2,
    ENC_ST_QP       = 0x45a,
    ENC_ST_ESM      = 0x4a2,
    ENC_ST_BLK_991  = 0x991,
    ENC_ST_TONE     = 0xa56,
    ENC_ST_INHIST   = 0xa63,
    ENC_ST_WORDS    = 0xbe2
};

void enc_state_init(uint16_t st[ENC_ST_WORDS]);

#endif
