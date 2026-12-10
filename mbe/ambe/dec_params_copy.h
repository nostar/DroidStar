/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_PARAMS_COPY_H
#define CLEAN_DEC_PARAMS_COPY_H

#include <stdint.h>
#include "dec_params_init.h"

void dec_params_copy(uint16_t dst[DP_WORDS], const uint16_t src[DP_WORDS]);

#endif
