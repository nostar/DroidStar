/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_golay23_error_trap.h"

#define GOLAY23_POLY 0x475u
#define GOLAY23_MASK 0x7FFFFFu

static int popcount11(unsigned v)
{
    int n = 0;
    v &= 0x7FFu;
    while (v) { n += (int)(v & 1u); v >>= 1; }
    return n;
}

int16_t fec_golay23_error_trap(uint32_t *cw, uint32_t *syn, int16_t maxw, int16_t pat,
                               int16_t trial_hi, uint16_t trial_lo)
{
    uint16_t s = (uint16_t)*syn;
    int r = 23, step, found = 0;
    for (step = 0; step < 23; step++) {
        s &= 0x7FFu;
        if (maxw >= popcount11((unsigned)(s ^ (uint16_t)pat)))
            continue;
        s = (uint16_t)(s << 1);
        if (s & 0x800u) s ^= GOLAY23_POLY;
        r--;
    }
    *syn = s;
    if (r > 0) {
        int64_t e = ((int64_t)trial_hi * 65536) | (int64_t)(int16_t)(uint16_t)(s ^ trial_lo);
        uint64_t l = (uint64_t)e << r;
        uint64_t rr = e < 0 ? ~((~(uint64_t)e) >> (23 - r)) : (uint64_t)e >> (23 - r);
        *cw ^= (uint32_t)((l ^ rr) & 0xFFFFFFFFu);
        *syn = (uint32_t)((uint64_t)e & 0xFFFFFFFFu);
        found = 1;
    }
    *cw &= GOLAY23_MASK;
    return (int16_t)found;
}
