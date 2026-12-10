/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_golay_soft_metric.h"

int16_t fec_golay_soft_metric(const int16_t *soft, int n, uint32_t cw, int b)
{
    uint16_t one = (uint16_t)(((uint32_t)1 << b) - 1u);
    uint64_t sum = 0;
    int i;
    for (i = 0; i < n; i++) {
        int bit = (int)((cw >> (i < 32 ? i : 31)) & 1u);
        int16_t d = (int16_t)(uint16_t)((uint16_t)soft[n - 1 - i] - (bit ? one : 0u));
        sum += (uint64_t)((int64_t)d * d);
    }
    return (int16_t)(uint16_t)(sum & 0xFFFFu);
}
