/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_frame_decode.h"
#include "util_fill16.h"

int fec_frame_decode(int16_t soft[FEC_DEC_SOFT], int b, uint16_t bits[FEC_DEC_BITS],
                     uint16_t st[FEC_ST_WORDS])
{
    uint16_t cnt[FEC_NCOUNTS];
    int16_t metric[2], nflip[2], ecnt[FEC_NCOUNTS];
    uint16_t msum;
    int k;

    st[FEC_ST_METRIC0] = 0;
    st[FEC_ST_NFLIP1] = 0;
    util_fill16(cnt, 0, FEC_NCOUNTS);
    if (fec_golay_c0_c1_decode(soft, b, bits, metric, nflip))
        return -1;
    msum = (uint16_t)((uint16_t)metric[0] + (uint16_t)metric[1]);
    st[FEC_ST_METRIC0] = (uint16_t)metric[0];
    st[FEC_ST_NFLIP1] = (uint16_t)nflip[1];
    cnt[0] = (uint16_t)nflip[0];
    cnt[1] = (uint16_t)nflip[1];

    for (k = 0; k < FEC_DEC_BITS - FEC_C0C1_BITS; k++)
        bits[FEC_C0C1_BITS + k] = (uint16_t)(soft[FEC_C0C1_SOFT + k] >> (b - 1));

    for (k = 0; k < FEC_NCOUNTS; k++) ecnt[k] = (int16_t)cnt[k];
    fec_frame_quality_update(st, ecnt, (int16_t)msum, b);
    return 0;
}
