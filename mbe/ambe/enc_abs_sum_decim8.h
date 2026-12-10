/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_ABS_SUM_DECIM8_H
#define CLEAN_ENC_ABS_SUM_DECIM8_H

#include <stdint.h>

int16_t enc_abs_sum_decim8(int16_t env[32], const int16_t x[256], int16_t exp_in);

#endif
