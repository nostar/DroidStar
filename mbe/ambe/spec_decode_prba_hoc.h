/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_DECODE_PRBA_HOC_H
#define CLEAN_SPEC_DECODE_PRBA_HOC_H

#include <stdint.h>
#include "quant_params_init.h"

#define SPEC_DEC_RHO 26214
#define SPEC_DEC_PRBA_BITS 31

void spec_decode_prba_hoc(int16_t *pred, int16_t *amps, int l, int16_t gain,
                          const uint16_t *q, const uint16_t **cur);

#endif
