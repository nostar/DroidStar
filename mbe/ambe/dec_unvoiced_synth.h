/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_UNVOICED_SYNTH_H
#define CLEAN_DEC_UNVOICED_SYNTH_H

#include <stdint.h>
#include "dec_params_init.h"
#include "dec_state_init.h"

#define DUS_UV_WORDS (DS_W_3BB - DS_SEED + 1)
#define DUS_MIN_N 80
#define DUS_MAX_N 84
#define DUS_MAX_L DP_NAMP

int dec_unvoiced_synth(int32_t *out, int n, uint16_t uv[DUS_UV_WORDS], const uint16_t p[DP_WORDS],
                       const int16_t *flags, int16_t level);

#endif
