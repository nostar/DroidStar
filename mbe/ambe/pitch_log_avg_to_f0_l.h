/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_LOG_AVG_TO_F0_L_H
#define CLEAN_PITCH_LOG_AVG_TO_F0_L_H

#include <stdint.h>

void pitch_log_avg_to_f0_l(int32_t flag_a, int32_t flag_b, int16_t x_a, int16_t x_b,
                           int16_t l_gain, int16_t *f0, int16_t *l);

#endif
