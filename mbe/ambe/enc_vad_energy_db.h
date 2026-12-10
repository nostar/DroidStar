/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_VAD_ENERGY_DB_H
#define CLEAN_ENC_VAD_ENERGY_DB_H

#include <stdint.h>

int16_t enc_vad_energy_db(const int32_t band[16], int16_t e_num, int16_t den);

#endif
