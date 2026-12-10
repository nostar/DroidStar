/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_PEAK_SEARCH_ITER_H
#define CLEAN_PITCH_PEAK_SEARCH_ITER_H

#include <stdint.h>

#define PITCH_SEARCH_STEPS 15

enum pitch_search_status {
    PITCH_SEARCH_OK = 0,
    PITCH_SEARCH_MISS = 1,
    PITCH_SEARCH_CONTRACT = 2
};

int pitch_peak_search_iter(const int16_t *x, const uint8_t *valid, int16_t a, int16_t b,
                           int16_t *f0, int *miss_lo, int *miss_hi);

int pitch_peak_search_iter_bounded(const int16_t *x, const uint8_t *valid, int lo, int hi, int16_t a, int16_t b,
                                   int16_t *f0, int *miss_lo, int *miss_hi);

#endif
