/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_BAND_DIFF_UPDATE_H
#define CLEAN_ENC_VAD_BAND_DIFF_UPDATE_H

#include <stdint.h>

struct vad_bf {
    int16_t m, e;
};

int enc_vad_band_diff_update(struct vad_bf *diff, struct vad_bf *acc, struct vad_bf *cnt,
                                     struct vad_bf a, struct vad_bf b, struct vad_bf gain,
                                     int16_t mode);

#endif
