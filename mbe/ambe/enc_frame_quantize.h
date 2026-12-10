/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_FRAME_QUANTIZE_H
#define CLEAN_ENC_FRAME_QUANTIZE_H

#include <stdint.h>
#include "dec_params_init.h"
#include "enc_state_init.h"

#define EFQ_FRAME_BITS 72
#define EFQ_TAIL_WORDS 24

#define EFQ_CMODE_NS        0x0040u
#define EFQ_CMODE_DTX       0x0800u
#define EFQ_CMODE_TONE_SEND 0x4000u

#define EFQ_FLAG_VOICE 0x0002u
#define EFQ_FLAG_TONE  0x8002u

enum efq_state_word {
    EFQ_ST_PREV  = 0x318,
    EFQ_ST_MASK  = 0x3de,
    EFQ_ST_LVL_HI = 0x3e0,
    EFQ_ST_LVL_LO = 0x459
};
#define EFQ_PT_BLK37C   0x0e
#define EFQ_LOG_OFFSET  (-377)

enum { EFQ_OK = 0, EFQ_NEED = 1, EFQ_BAD = -1 };

struct efq_io {
    uint16_t st[ENC_ST_WORDS];
    uint8_t st_valid[ENC_ST_WORDS], st_need[ENC_ST_WORDS], st_def[ENC_ST_WORDS];
    uint16_t p0[DP_WORDS], p1[DP_WORDS];
    uint8_t p0_valid[DP_WORDS], p0_need[DP_WORDS], p1_valid[DP_WORDS], p1_need[DP_WORDS];
    uint16_t tail[EFQ_TAIL_WORDS];
    uint16_t bits[EFQ_FRAME_BITS];
    uint16_t flags;
};

int enc_frame_quantize(struct efq_io *io, uint16_t cmode);

#endif
