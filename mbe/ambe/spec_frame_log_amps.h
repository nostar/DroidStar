/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_FRAME_LOG_AMPS_H
#define CLEAN_SPEC_FRAME_LOG_AMPS_H

#include <stdint.h>

#define SFLA_BINS 129
#define SFLA_SLOT_WORDS 258
#define SFLA_FLOOR_BIT 0x4000u

void spec_frame_log_amps(int16_t *out, const int32_t spec[SFLA_BINS], int16_t e0, int16_t f0, int count,
                         int16_t off, uint32_t vuv, int16_t *level);

void spec_frame_log_amps_span(int16_t f0, int count, uint32_t vuv, int *nread, int *nwrite);

#endif
