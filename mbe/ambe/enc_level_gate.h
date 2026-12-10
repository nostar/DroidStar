/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_LEVEL_GATE_H
#define CLEAN_ENC_LEVEL_GATE_H

#include <stdint.h>

enum { GATE_LEVEL = 0x24, GATE_NOISE = 0x28, GATE_METRIC_M = 0x29, GATE_METRIC_E = 0x39 };

int16_t enc_level_gate(int16_t level, int16_t noise, int16_t metric_m, int16_t metric_e);

#endif
