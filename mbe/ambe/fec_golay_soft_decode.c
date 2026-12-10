/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_golay_soft_decode.h"
#include "fec_golay23_decode.h"
#include "fec_golay_soft_metric.h"
#include "bits_popcount_parity.h"

static uint32_t extend(uint32_t c)
{
    uint32_t cw = fec_golay23_decode((uint32_t)((int32_t)c >> 1));
    int par;
    bits_popcount_parity((int64_t)(int32_t)cw, 23, &par);
    return (cw << 1) | (uint32_t)(par & 1);
}

uint32_t fec_golay_soft_decode(uint32_t cand[FEC_CHASE_PATTERNS], const int16_t *soft, int b,
                               int16_t *errors, int *ok)
{
    uint32_t best, w;
    int16_t err = 0, m;
    int j;

    *ok = fec_chase_test_patterns(cand, soft, FEC_GOLAY_SOFT_BITS, b) == FEC_CHASE_FLIPS;
    if (!*ok) {
        *errors = 0;
        return 0;
    }
    best = extend(cand[0]);
    if (b >= 2 && best != cand[0]) {
        err = fec_golay_soft_metric(soft, FEC_GOLAY_SOFT_BITS, best, b);
        for (j = 1; j < FEC_CHASE_PATTERNS; j++) {
            w = extend(cand[j]);
            m = fec_golay_soft_metric(soft, FEC_GOLAY_SOFT_BITS, w, b);
            if (m < err) {
                err = m;
                best = w;
            }
        }
    }
    *errors = err;
    return best;
}
