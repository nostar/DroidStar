/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_BAND_UPDATE_H
#define CLEAN_ENC_VAD_BAND_UPDATE_H

#include <stdint.h>

#define VAD_NBANDS 16

struct vad_band_update {
    int32_t prev[VAD_NBANDS];
    int16_t prev_e;
    int16_t lvl_m[VAD_NBANDS];
    int16_t lvl_e[VAD_NBANDS];
    int16_t trk_m[VAD_NBANDS];
    int16_t trk_e[VAD_NBANDS];
    int16_t cnt[VAD_NBANDS];
    int16_t pair_m[VAD_NBANDS / 2];
    int16_t diff0;
    int16_t score;
    int16_t peak;
    int16_t avg;
};

int enc_vad_band_update(struct vad_band_update *st, const int32_t cur[VAD_NBANDS],
                                int16_t cur_e, int16_t t1, int16_t count, int16_t gain,
                                int16_t g0, int16_t *ret, uint16_t *cnt_read);

#endif
