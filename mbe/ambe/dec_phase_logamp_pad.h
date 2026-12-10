/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_PHASE_LOGAMP_PAD_H
#define CLEAN_DEC_PHASE_LOGAMP_PAD_H

#include <stdint.h>

#define DEC_PHASE_PAD_LO  20
#define DEC_PHASE_PAD_LEN 105

void dec_phase_logamp_pad(int16_t *buf, const int16_t *amp, int L);

#endif
