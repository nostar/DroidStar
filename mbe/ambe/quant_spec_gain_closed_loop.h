/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_QUANT_SPEC_GAIN_CLOSED_LOOP_H
#define CLEAN_QUANT_SPEC_GAIN_CLOSED_LOOP_H

#include <stdint.h>
#include "dec_params_init.h"
#include "quant_params_init.h"

#define QSGC_RHO 26214

int quant_spec_gain_closed_loop(int16_t *p, int16_t *gain, const uint16_t *q, int closed, int ia, int ib,
                                uint16_t **cur);

#endif
