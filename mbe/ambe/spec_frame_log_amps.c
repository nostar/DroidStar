/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_frame_log_amps.h"
#include "spec_harmonic_log_amps.h"
#include "offset_clamp.h"
#include "enc_logspec_floor.h"

static int floor_top(int16_t f0)
{
    if (f0 > 13107) return -1;
    return f0 > 6554 ? 0 : f0 > 4369 ? 1 : 2;
}

void spec_frame_log_amps_span(int16_t f0, int count, uint32_t vuv, int *nread, int *nwrite)
{
    int n = count > 0 ? count : 0, k = (vuv & SFLA_FLOOR_BIT) ? floor_top(f0) : -1;
    *nwrite = k + 1 > n ? k + 1 : n;
    *nread = k >= 0 && k + 2 > n ? k + 2 : 0;
}

void spec_frame_log_amps(int16_t *out, const int32_t spec[SFLA_BINS], int16_t e0, int16_t f0, int count,
                         int16_t off, uint32_t vuv, int16_t *level)
{
    spec_harmonic_log_amps(out, spec, f0, count, e0, off);
    offset_clamp(out, count);
    if (vuv & SFLA_FLOOR_BIT) enc_logspec_floor(out, level, f0);
}
