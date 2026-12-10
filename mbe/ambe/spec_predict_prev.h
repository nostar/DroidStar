/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_SPEC_PREDICT_PREV_H
#define CLEAN_SPEC_PREDICT_PREV_H

#include <stdint.h>
#include "spec_pred_resample.h"

void spec_predict_prev(int16_t *x, const int16_t prev[SPEC_PRED_NPREV], int l, int lp, int16_t rho);

#endif
