/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_SELECT_FINAL_H
#define CLEAN_PITCH_SELECT_FINAL_H

#include <stdint.h>

#define PSF_CANDS 5

int16_t pitch_select_final(const int16_t val[PSF_CANDS], const int16_t score[PSF_CANDS],
                           int16_t prev, int16_t i, int16_t j);

int pitch_select_final_step(const int16_t val[PSF_CANDS], const int16_t score[PSF_CANDS], unsigned known,
                            int16_t prev, int16_t i, int16_t j, int16_t *out);

#endif
