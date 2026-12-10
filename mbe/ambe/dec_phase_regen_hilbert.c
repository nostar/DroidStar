/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_phase_regen_hilbert.h"
#include "clean.h"

static const int16_t hilbert_coef[10] = {
    0x47eb, 0x17f9, 0x0e62, 0x0a46, 0x07fe, 0x068a, 0x0588, 0x04cb, 0x043b, 0x03c9
};

void dec_phase_regen_hilbert(int16_t *phi, const int16_t *buf, int n)
{
    int k, j;
    for (k = 0; k < n; k++) {
        int64_t up = 0, dn = 0, d;
        int32_t a;
        for (j = 0; j < 10; j++) {
            up += 2 * (int64_t)buf[21 + k + 2 * j] * hilbert_coef[j];
            dn += 2 * (int64_t)buf[19 + k - 2 * j] * hilbert_coef[j];
        }
        d = up - dn;
        a = (int32_t)(uint32_t)(uint64_t)d >> 30;
        if (a < 0) a += 1;
        d -= (int64_t)a * ((int64_t)1 << 30);
        phi[k] = (int16_t)(uint16_t)(((uint64_t)d >> 15) & 0xFFFFu);
    }
    if (n < DEC_PHASE_OUT) util_fill16((uint16_t *)phi + n, 0, DEC_PHASE_OUT - n);
}
