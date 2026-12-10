/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_PRBA_HOC_TO_LOG_AMPS_H
#define CLEAN_SPEC_PRBA_HOC_TO_LOG_AMPS_H

#include <stdint.h>

int32_t spec_prba_hoc_to_log_amps(int16_t *out, int l, int16_t gain, int16_t *prba,
                                  int16_t *t, const int16_t *jlen);

#endif
