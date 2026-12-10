/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_DEC_SPEC_AVG_RESAMPLED_H
#define CLEAN_DEC_SPEC_AVG_RESAMPLED_H

#include <stdint.h>
#include "spec_pred_resample.h"

void dec_spec_avg_resampled(int16_t *y, const int16_t a[SPEC_PRED_NPREV], int la,
                            const int16_t b[SPEC_PRED_NPREV], int lb, int l);

#endif
