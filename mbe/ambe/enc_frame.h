/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_FRAME_H
#define CLEAN_ENC_FRAME_H

#include <stdint.h>
#include "enc_state_init.h"
#include "enc_frame_quantize.h"

#define EF_N_LO 76
#define EF_N_HI 84
#define EF_TAIL 0x72

enum { EF_OK = 0, EF_NEED = 1, EF_BAD = -1 };

struct ef_io {
    uint16_t st[ENC_ST_WORDS];
    uint8_t st_valid[ENC_ST_WORDS], st_need[ENC_ST_WORDS], st_def[ENC_ST_WORDS];
    uint16_t bits[EFQ_FRAME_BITS];
    uint16_t flags;
    int n;
};

int enc_frame(struct ef_io *io, const int16_t *x, int16_t n_req, int16_t half, uint16_t cmode);

#endif
