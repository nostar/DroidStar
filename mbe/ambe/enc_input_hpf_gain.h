/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_INPUT_HPF_GAIN_H
#define CLEAN_ENC_INPUT_HPF_GAIN_H

#include <stdint.h>
#include "util_hpf_iir32.h"

#define ENC_INPUT_MAX 84

void enc_input_hpf_gain(int16_t *y, const int16_t *x, int32_t st[HPF_NSTATE], int n);

#endif
