/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_HARMONIC_LOG_AMPS_H
#define CLEAN_SPEC_HARMONIC_LOG_AMPS_H

#include <stdint.h>

#define SHLA_LAST 127
#define SHLA_FLOOR (-30720)

void spec_harmonic_log_amps(int16_t *out, const int32_t *spec, int16_t f0, int count, int16_t e0, int16_t off);

int spec_harmonic_log_amps_span(int16_t f0, int count, int *first, int *last);

#endif
