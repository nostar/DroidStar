/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_chase_test_patterns.h"
#include "fec_chase_least_reliable.h"
#include "fec_soft_pack.h"

int fec_chase_test_patterns(uint32_t out[FEC_CHASE_PATTERNS], const int16_t *soft, int n, int b)
{
    uint32_t masks[FEC_CHASE_FLIPS];
    uint32_t hard;
    int found, j, i;
    found = fec_chase_least_reliable(masks, soft, n, FEC_CHASE_FLIPS, b);
    if (found != FEC_CHASE_FLIPS)
        return found;
    hard = (uint32_t)((uint64_t)fec_soft_pack(soft, n, b) & 0xFFFFFFFFu);
    out[0] = hard;
    for (j = 1; j < FEC_CHASE_PATTERNS; j++) {
        uint32_t w = hard;
        for (i = 0; i < FEC_CHASE_FLIPS; i++)
            if ((j >> i) & 1) w ^= masks[i];
        out[j] = w;
    }
    return found;
}
