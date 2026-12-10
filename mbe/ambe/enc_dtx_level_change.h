/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_DTX_LEVEL_CHANGE_H
#define CLEAN_ENC_DTX_LEVEL_CHANGE_H

#include <stdint.h>

enum { DTX_REC_LEVEL_SUM = 0x20, DTX_REC_BAND_M = 41, DTX_REC_BAND_E = 57, DTX_BANDS = 16 };

int16_t enc_dtx_level_change(int16_t level[16], int32_t *level_sum,
                             const int16_t band_m[16], const int16_t band_e[16]);

#endif
