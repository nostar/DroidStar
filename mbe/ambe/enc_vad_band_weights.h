/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_BAND_WEIGHTS_H
#define CLEAN_ENC_VAD_BAND_WEIGHTS_H

#include <stdint.h>

void enc_vad_band_weights(int16_t w[16], const int16_t x[16], const int16_t e[16]);

#endif
