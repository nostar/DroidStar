/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_PEAK_TO_REST_RATIO_H
#define CLEAN_PITCH_PEAK_TO_REST_RATIO_H

#include <stdint.h>

int16_t pitch_peak_to_rest_ratio(int32_t peak, int32_t total, int16_t *exp);

#endif
