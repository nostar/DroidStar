/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_UTIL_PARAM_FIELDS_XFER_H
#define CLEAN_UTIL_PARAM_FIELDS_XFER_H

#include <stdint.h>

#define PFX_WORDS 48

void util_param_fields_xfer(uint16_t buf[PFX_WORDS], uint16_t rec[PFX_WORDS], int to_buf);

#endif
