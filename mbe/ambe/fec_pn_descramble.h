/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_PN_DESCRAMBLE_H
#define CLEAN_FEC_PN_DESCRAMBLE_H

#include <stdint.h>

void fec_pn_descramble(int16_t *soft, int n, uint16_t seed, int16_t max);

#endif
