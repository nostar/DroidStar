/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_golay23_decode.h"
#include "fec_golay23_error_trap.h"

#define GOLAY23_POLY 0x475u

uint32_t fec_golay23_decode(uint32_t cw)
{
    uint32_t syn = 0;
    int k;
    for (k = 22; k >= 0; k--) {
        syn <<= 1;
        if ((cw >> k) & 1u) syn ^= 1u;
        if (syn & 0x800u) syn ^= GOLAY23_POLY;
    }
    if (fec_golay23_error_trap(&cw, &syn, 3, 0, 0, 0))
        return cw;
    if (fec_golay23_error_trap(&cw, &syn, 2, 870, 1, 870))
        return cw;
    (void)fec_golay23_error_trap(&cw, &syn, 2, 1740, 2, 1740);
    return cw;
}
