/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_BAND_RESET_H
#define CLEAN_ENC_VAD_BAND_RESET_H

#include <stdint.h>

int16_t enc_vad_band_reset(int16_t *m, int16_t *e, int16_t new_m, int16_t new_e);

#endif
