/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_PARAMS_INIT_H
#define CLEAN_QUANT_PARAMS_INIT_H

#include <stdint.h>

enum quant_params_word {
    QP_MODE   = 0x00,
    QP_L      = 0x01,
    QP_W2     = 0x02,
    QP_W3     = 0x03,
    QP_W4     = 0x04,
    QP_W5     = 0x05,
    QP_VUV    = 0x06,
    QP_F0     = 0x08,
    QP_W9     = 0x09,
    QP_AMP    = 0x0A,
    QP_NAMP   = 56,
    QP_W42    = 0x42,
    QP_W43    = 0x43,
    QP_W44    = 0x44,
    QP_W45    = 0x45,
    QP_REPEAT = 0x46,
    QP_WORDS  = 0x47
};

void quant_params_init(uint16_t q[QP_WORDS]);

#endif
