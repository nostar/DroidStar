/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_PARAMS_COMMIT_H
#define CLEAN_DEC_PARAMS_COMMIT_H

#include <stdint.h>
#include "dec_params_init.h"
#include "quant_params_init.h"

int dec_params_commit(uint16_t q[QP_WORDS], const uint16_t p[DP_WORDS], int16_t force);

#endif
