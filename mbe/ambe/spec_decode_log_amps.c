/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_decode_log_amps.h"

void spec_decode_log_amps(int16_t *p, int16_t gain, const uint16_t *q, const uint16_t **cur)
{
    int16_t pred[SPEC_NAMP];
    int l = p[VC_L];

    spec_decode_prba_hoc(pred, &p[VC_AMP], l, gain, q, cur);
    spec_add_residual_fill56(&p[VC_AMP], pred, l);
}
