/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_TONE_PARAMS_SETUP_H
#define CLEAN_DEC_TONE_PARAMS_SETUP_H

#include <stdint.h>
#include "dec_params_init.h"

int16_t dec_tone_params_setup(uint16_t p[DP_WORDS], int16_t amp, int16_t id);

#endif
