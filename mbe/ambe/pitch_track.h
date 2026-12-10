/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_PITCH_TRACK_H
#define CLEAN_PITCH_TRACK_H

#include <stdint.h>
#include "pitch_candidate_check.h"
#include "enc_level_tracker.h"

enum {
    PT_PITCH = 0,
    PT_PITCH_OUT = 1,
    PT_PITCH_HIST = 2,
    PT_CONF = 5,
    PT_CONF_OUT = 6,
    PT_CONF_HIST = 7,
    PT_WORDS = 10
};

enum {
    PT_OK = 0,
    PT_NEED_RANGE = 1,
    PT_NEED_MARKS = 2,
    PT_BAD = -1
};

struct pitch_track_in {
    const int16_t *x;
    const uint8_t *xvalid;
    int xlo, xhi;
    const int32_t *spec;
    uint8_t xu[PCC_WIN];
    uint8_t su[PCWE_BINS];
    uint8_t wu[PCC_NSTK];
    int miss_lo, miss_hi;
};

int pitch_track(int16_t h[PT_WORDS], int16_t trk[TRK_WORDS], int16_t flag, struct pitch_track_in *in,
                int16_t *pitch);

#endif
