/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_FRAME_ENCODE_ENTRY_H
#define CLEAN_FEC_FRAME_ENCODE_ENTRY_H

#include <stdint.h>
#include "fec_dstar_frame_encode.h"

void fec_frame_encode_entry(const uint16_t in[FEC_FRAME_IN_WORDS], uint16_t frame[FEC_FRAME_OUT_WORDS]);

#endif
