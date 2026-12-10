/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_DTX_STATE_RESET_H
#define CLEAN_ENC_DTX_STATE_RESET_H

#include <stdint.h>

enum { DTX_LEVEL_SUM = 0x20, DTX_FLAGS = 0x22 };

int16_t enc_dtx_state_reset(uint16_t flags, int32_t *level_sum);

#endif
