/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_VOICED_LEVEL_SMOOTH_H
#define CLEAN_DEC_VOICED_LEVEL_SMOOTH_H

#include <stdint.h>

int16_t dec_voiced_level_smooth(uint32_t vuv_mask, int16_t level, int16_t x);

#endif
