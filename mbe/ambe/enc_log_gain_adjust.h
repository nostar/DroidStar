/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_LOG_GAIN_ADJUST_H
#define CLEAN_ENC_LOG_GAIN_ADJUST_H

#include <stdint.h>

int enc_log_gain_factor(int16_t *g, int16_t lvl_m, int16_t lvl_e, int16_t limit,
                                int16_t cap, int16_t used, int16_t used2, int16_t slope);

void enc_log_gain_adjust(int16_t *w, int16_t lvl_m, int16_t lvl_e, int16_t limit,
                                 int16_t cap, int16_t used, int16_t used2, int16_t slope);

#endif
