/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_AMP_ENVELOPE_TABLE_H
#define CLEAN_DEC_AMP_ENVELOPE_TABLE_H

#include <stdint.h>

int dec_amp_envelope_table(int32_t c, int16_t a0, int16_t a1, int16_t b, int n,
                                   int16_t *mant, int16_t *expo);

#endif
