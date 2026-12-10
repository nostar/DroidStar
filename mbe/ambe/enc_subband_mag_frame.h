/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_SUBBAND_MAG_FRAME_H
#define CLEAN_ENC_SUBBAND_MAG_FRAME_H

#include <stdint.h>
#include "spec_subband_mags.h"

enum {
    ESM_EXP   = 0x310,
    ESM_AGE   = 0x317,
    ESM_HIST  = 0x31e,
    ESM_POS   = 0x4ee,
    ESM_SIZE  = 0x4ef
};
#define ESM_SLOTS   7
#define ESM_HISTW   80
#define ESM_MAXSUB  11

int16_t enc_subband_mag_steps(int16_t pos, int16_t step, int16_t *len, int16_t *rem);

int enc_subband_mag_exp_reads(const int16_t *st, int16_t nsub);

int16_t enc_subband_mag_frame(int16_t *st, int16_t step, const int16_t *win, int32_t acc[SSM_BANDS],
                              int16_t *nsub2, int16_t *bands, int16_t *track);

#endif
