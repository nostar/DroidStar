/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_PRBA_DCT_ENCODE_H
#define CLEAN_SPEC_PRBA_DCT_ENCODE_H

#include <stdint.h>

#define SPDE_BLOCKS 4
#define SPDE_PRBA   8
#define SPDE_KEEP   6

int spec_prba_dct_encode(int16_t prba[SPDE_PRBA], int16_t *resid, const int16_t *amp, const int16_t *pred,
                         int n, const int16_t blk[SPDE_BLOCKS]);

#endif
