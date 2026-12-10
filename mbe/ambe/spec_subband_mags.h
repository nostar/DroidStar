/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_SUBBAND_MAGS_H
#define CLEAN_SPEC_SUBBAND_MAGS_H

#include <stdint.h>

#define SSM_BANDS    16
#define SSM_WIN      32
#define SSM_HOP      4
#define SSM_HIST     112
#define SSM_BAND_STRIDE  26
#define SSM_BAND_OFF     4
#define SSM_TRACK_STRIDE 11

void spec_subband_mags(int16_t *track, int16_t *bands, int32_t acc[SSM_BANDS], int16_t hist[SSM_HIST],
                       const int16_t *x, int nsub, int16_t t0, int16_t t1);

#endif
