/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_osc_phase_step.h"

static int64_t asr64(int64_t v, int n)
{
    return v >= 0 ? (int64_t)((uint64_t)v >> n) : -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

int64_t dec_osc_phase_step(int32_t *phase, int16_t inc, const int16_t tab[257])
{
    uint32_t p = (uint32_t)*phase;
    int i = (int)((p >> 16) & 0xFFu);
    int64_t f = (int64_t)((p & 0xFFFFu) >> 1);
    int64_t a = (int64_t)tab[i] * 32768, b = (int64_t)tab[i + 1] * 32768;
    *phase = (int32_t)(p + (uint32_t)((int32_t)inc * 32));
    return a + 2 * asr64(b - a, 16) * f;
}
