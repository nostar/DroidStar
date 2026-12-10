/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_FRAME_PARAMS_H
#define CLEAN_DEC_FRAME_PARAMS_H

#include <stdint.h>
#include "dec_params_init.h"
#include "quant_params_init.h"

#define DFP_MAX_BITS 48

enum {
    DFP_OK = 0,
    DFP_NEED = 1,
    DFP_BAD = -1
};

struct dfp_masks {
    uint8_t pvalid[DP_WORDS], qvalid[QP_WORDS];
    int nbits;
    uint8_t pneed[DP_WORDS], qneed[QP_WORDS];
    int nbits_need;
    uint8_t pdef[DP_WORDS], ddef[DP_WORDS], qdef[QP_WORDS];
};

int dec_frame_params(uint16_t p[DP_WORDS], uint16_t d[DP_WORDS], uint16_t q[QP_WORDS],
                     const uint16_t *bits, int16_t t1, int16_t *ret, struct dfp_masks *m);

#endif
