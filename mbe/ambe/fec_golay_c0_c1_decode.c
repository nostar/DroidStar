/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_golay_c0_c1_decode.h"
#include "fec_golay_soft_decode.h"
#include "fec_pn_descramble.h"
#include "bits_popcount_parity.h"
#include "bits_unpack_msb.h"

int fec_golay_c0_c1_decode(int16_t soft[FEC_C0C1_SOFT], int b, uint16_t bits[FEC_C0C1_BITS],
                           int16_t metric[2], int16_t nflip[2])
{
    uint32_t cand[FEC_CHASE_PATTERNS], w;
    uint16_t data;
    int k, ok, par;
    for (k = 0; k < 2; k++) {
        int16_t *word = soft + FEC_GOLAY_SOFT_BITS * k;
        w = fec_golay_soft_decode(cand, word, b, &metric[k], &ok);
        if (!ok) return -1;
        nflip[k] = (int16_t)bits_popcount_parity((int64_t)(int32_t)cand[0] ^ (int64_t)(int32_t)w, 24, &par);
        data = (uint16_t)(((int32_t)w >> 12) & 4095);
        if (k == 0)
            fec_pn_descramble(word + FEC_GOLAY_SOFT_BITS, FEC_GOLAY_SOFT_BITS, data,
                              (int16_t)(uint16_t)((1u << b) - 1u));
        bits_unpack_msb(bits + 12 * k, data, 12);
    }
    return 0;
}
