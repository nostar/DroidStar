/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_CHASE_LEAST_RELIABLE_H
#define CLEAN_FEC_CHASE_LEAST_RELIABLE_H

#include <stdint.h>

int fec_chase_least_reliable(uint32_t *masks, const int16_t *soft, int n, int k, int b);

#endif
