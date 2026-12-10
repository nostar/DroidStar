/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_SUBBAND_POWER_BANK_H
#define CLEAN_SPEC_SUBBAND_POWER_BANK_H

#include <stdint.h>
#include "spec_subband_fft_power.h"
#include "enc_level_gate.h"
#include "enc_level_atten_gain.h"

#define SSPB_PASSES   8
#define SSPB_HSTRIDE 49
#define SSPB_XSTRIDE 11
#define SSPB_SPEC    (SSPB_PASSES * SSFP_POWER)
#define SSPB_TAIL    (SSFP_POWER / 2)
#define SSPB_ACC_E0  (-30)
#define SSPB_STATE_WORDS 0x9c

int16_t spec_subband_power_bank(int16_t out[SSFP_POWER], int16_t spec[SSPB_SPEC], int16_t exps[SSPB_PASSES],
                                int32_t tail[SSPB_TAIL], const int16_t *hist, const int16_t *newx, int nnew,
                                const int16_t bounds[SSFP_BANDS + 1], const int16_t shifts[SSFP_BANDS + 1],
                                const int16_t st[SSPB_STATE_WORDS]);

#endif
