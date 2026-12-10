/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_CANDIDATE_CHECK_H
#define CLEAN_PITCH_CANDIDATE_CHECK_H

#include <stdint.h>
#include "pitch_spectral_check.h"

#define PCC_WIN   32
#define PCC_NEED  1
#define PCC_BAD   (-1)

struct pcc_args {
    int16_t p;
    int16_t prev;
    int16_t ratio;
    int16_t count;
    int16_t stk[5];
};
enum {
    PCC_REF1 = 0,
    PCC_REF2,
    PCC_REF3,
    PCC_SCORE,
    PCC_FLAG,
    PCC_NSTK
};

int pitch_candidate_check(const int16_t x[PCC_WIN], const int32_t spec[PCWE_BINS], const struct pcc_args *a,
                          uint8_t xu[PCC_WIN], uint8_t su[PCWE_BINS], uint8_t wu[PCC_NSTK], int16_t *out, int16_t *ret);

#endif
