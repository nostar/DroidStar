/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_VUV_BY_FRAME_TYPE_H
#define CLEAN_DEC_VUV_BY_FRAME_TYPE_H

#include <stdint.h>
#include "dec_params_init.h"
#include "dec_vuv_to_harmonics.h"

int dec_vuv_by_frame_type(int16_t *flags, uint16_t p[DP_WORDS], int *vuv_written);

#endif
