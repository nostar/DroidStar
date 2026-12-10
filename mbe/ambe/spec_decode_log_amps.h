/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_DECODE_LOG_AMPS_H
#define CLEAN_SPEC_DECODE_LOG_AMPS_H

#include <stdint.h>
#include "dec_vuv_carry_amp_limit.h"
#include "spec_decode_prba_hoc.h"
#include "spec_add_residual_fill56.h"

void spec_decode_log_amps(int16_t *p, int16_t gain, const uint16_t *q, const uint16_t **cur);

#endif
