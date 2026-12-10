/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_prba_dct_encode.h"
#include "dct_forward.h"
#include "util_fill16.h"

static int16_t clamp(int32_t v)
{
    if (v >= 32768) return 32767;
    return (int16_t)(v < -32767 ? -32767 : v);
}

static int32_t s32(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (int32_t)(u >= 0x80000000u ? (int64_t)u - 0x100000000ll : (int64_t)u);
}

static int32_t asr15(int32_t v)
{
    return v >= 0 ? (int32_t)((uint32_t)v >> 15) : -(int32_t)((uint32_t)(-(v + 1)) >> 15) - 1;
}

int spec_prba_dct_encode(int16_t prba[SPDE_PRBA], int16_t *resid, const int16_t *amp, const int16_t *pred,
                         int n, const int16_t blk[SPDE_BLOCKS])
{
    int i, b, off = 0;
    for (b = 0; b < SPDE_BLOCKS; b++) {
        int len = blk[b];
        if (len < 1 || len > 56 || off + (len < 2 ? 2 : len) > n) return 1;
        off += len;
    }

    for (i = 0; i < n; i++) resid[i] = clamp((int32_t)amp[i] - pred[i]);

    for (b = 0, off = 0; b < SPDE_BLOCKS; b++) {
        int len = blk[b];
        dct_forward(resid + off, len, SPDE_KEEP);
        prba[2 * b] = resid[off];
        prba[2 * b + 1] = resid[off + 1];
        if (len > SPDE_KEEP) util_fill16((uint16_t *)resid + off + SPDE_KEEP, 0, len - SPDE_KEEP);
        off += len;
    }

    for (b = 0; b < SPDE_BLOCKS; b++) {
        int32_t c1 = prba[2 * b], c2 = prba[2 * b + 1];
        prba[2 * b] = clamp(asr15(s32((int64_t)c1 * 32768 + (int64_t)46340 * c2)));
        prba[2 * b + 1] = clamp(asr15(s32((int64_t)c1 * 32768 - (int64_t)46340 * c2)));
    }
    dct_forward(prba, SPDE_PRBA, SPDE_PRBA);
    return 0;
}
