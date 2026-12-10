/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FIX_DIV_NORM_H
#define CLEAN_FIX_DIV_NORM_H

#include <stdint.h>

int16_t fix_div_norm(int32_t num, int16_t den, int16_t e_num, int16_t e_den, int16_t *e_out);

#endif
