/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_GOLAY_ENCODE_H
#define CLEAN_FEC_GOLAY_ENCODE_H

#include <stdint.h>

int64_t fec_golay_encode(const int16_t *rows, int nrows, int16_t data, int maskbits);

#endif
