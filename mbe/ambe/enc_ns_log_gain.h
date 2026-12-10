/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_NS_LOG_GAIN_H
#define CLEAN_ENC_NS_LOG_GAIN_H

#include <stdint.h>

#define NSL_FLOOR (-30720)

void enc_ns_log_gain(int16_t *out, const int16_t *tab, int16_t w, int count, uint32_t mask);

void enc_ns_log_gain_index(int16_t *idx, int16_t w, int count);

#endif
