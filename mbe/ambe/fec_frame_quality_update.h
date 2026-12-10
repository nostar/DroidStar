/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_FRAME_QUALITY_UPDATE_H
#define CLEAN_FEC_FRAME_QUALITY_UPDATE_H

#include <stdint.h>
#include "fec_state_init.h"

#define FEC_NCOUNTS 18
#define FEC_FLAG_REPEAT 1u
#define FEC_FLAG_MUTE 3u

int16_t fec_quality_soft_bound(int softness, int16_t limit_b);

void fec_frame_quality_update(uint16_t st[FEC_ST_WORDS], const int16_t cnt[FEC_NCOUNTS],
                              int16_t metric, int softness);

#endif
