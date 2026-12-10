/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_phase_logamp_pad.h"
#include "clean.h"

#define RAMP_STEP 1477

void dec_phase_logamp_pad(int16_t *buf, const int16_t *amp, int L)
{
    int16_t *b = buf + DEC_PHASE_PAD_LO;
    int j;
    buf[DEC_PHASE_PAD_LO - 1] = 0;
    util_copy16((uint16_t *)b, (const uint16_t *)amp, L);
    if (L < 64) {
        int32_t v = amp[L - 1];
        for (j = 0; j < 64 - L; j++) {
            v -= RAMP_STEP;
            if (v < -32768) v = -32768;
            b[L + j] = (int16_t)v;
        }
    }
    if (L >= 46)
        for (j = 0; j <= L - 46; j++) buf[84 + j] = buf[82 - j];
    for (j = 0; j < 19; j++) buf[18 - j] = buf[20 + j];
}
