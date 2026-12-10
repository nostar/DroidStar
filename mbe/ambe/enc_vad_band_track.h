/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_BAND_TRACK_H
#define CLEAN_ENC_VAD_BAND_TRACK_H

#include <stdint.h>

int16_t enc_vad_band_track(int16_t *m, int16_t *e, int16_t new_m, int16_t new_e,
                                   int16_t up_m, int16_t count);

#endif
