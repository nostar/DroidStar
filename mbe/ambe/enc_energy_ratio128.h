/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_ENC_ENERGY_RATIO128_H
#define CLEAN_ENC_ENERGY_RATIO128_H

#include <stdint.h>

int16_t enc_energy_ratio128(const int32_t num[128], int16_t num_exp, const int32_t den[128],
                            int16_t den_exp, int16_t *e_out);

#endif
