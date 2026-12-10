/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_INIT_H
#define CLEAN_FEC_INIT_H

#include <stdint.h>
#include "fec_state_init.h"

int16_t fec_init(uint16_t st[FEC_ST_WORDS]);

#endif
