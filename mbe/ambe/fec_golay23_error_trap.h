/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_GOLAY23_ERROR_TRAP_H
#define CLEAN_FEC_GOLAY23_ERROR_TRAP_H

#include <stdint.h>

int16_t fec_golay23_error_trap(uint32_t *cw, uint32_t *syn, int16_t maxw, int16_t pat,
                               int16_t trial_hi, uint16_t trial_lo);

#endif
