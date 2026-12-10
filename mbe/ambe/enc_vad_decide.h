/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_DECIDE_H
#define CLEAN_ENC_VAD_DECIDE_H

#include <stdint.h>

int16_t enc_vad_decide(int16_t *metric, int16_t ref, int16_t energy, int16_t noise,
                       int16_t adapt, int16_t history, int16_t frames);

#endif
