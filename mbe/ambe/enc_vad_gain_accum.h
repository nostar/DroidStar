/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_GAIN_ACCUM_H
#define CLEAN_ENC_VAD_GAIN_ACCUM_H

#include <stdint.h>

struct vad_gain_acc {
    int16_t hm, he;
    int16_t gm, ge;
    int16_t xm, xe;
    int16_t ym, ye;
};

void enc_vad_gain_accum(struct vad_gain_acc *st, int16_t t_m, int16_t t_e,
                                int16_t new_m, int16_t new_e, int16_t trk_m, int16_t trk_e,
                                int16_t mode, int16_t k);

#endif
