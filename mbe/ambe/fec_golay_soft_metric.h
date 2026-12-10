/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_FEC_GOLAY_SOFT_METRIC_H
#define CLEAN_FEC_GOLAY_SOFT_METRIC_H

#include <stdint.h>

int16_t fec_golay_soft_metric(const int16_t *soft, int n, uint32_t cw, int b);

#endif
