/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_PRED_RESAMPLE_H
#define CLEAN_SPEC_PRED_RESAMPLE_H

#include <stdint.h>

#define SPEC_PRED_NPREV 56

int32_t spec_pred_resample_step(int l, int lp);

int spec_pred_resample_index(int32_t step, int i);

int64_t spec_pred_resample(int16_t *y, const int16_t prev[SPEC_PRED_NPREV], int l, int lp);

#endif
