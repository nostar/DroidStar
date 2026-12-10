/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_VUV_TO_HARMONICS_H
#define CLEAN_DEC_VUV_TO_HARMONICS_H

#include <stdint.h>

#define DEC_VUV_HARM 56

void dec_vuv_to_harmonics(int16_t *out, uint16_t vuv, int16_t step, int n);

#endif
