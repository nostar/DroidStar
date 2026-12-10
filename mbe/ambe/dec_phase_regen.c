/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_phase_regen.h"

void dec_phase_regen(int16_t *phi, const int16_t *amp, int L)
{
    int16_t buf[DEC_PHASE_PAD_LEN];
    dec_phase_logamp_pad(buf, amp, L);
    dec_phase_regen_hilbert(phi, buf, L);
}
