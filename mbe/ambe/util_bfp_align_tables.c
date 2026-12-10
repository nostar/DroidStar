/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_bfp_align_tables.h"

static int norm_s(int16_t m)
{
    int k = 0;
    while (k < 14 && !((uint16_t)((uint16_t)m << k) & 0x4000u)) k++;
    return k;
}

static int16_t align(int16_t x, int16_t t)
{
    if (t > 0) return t >= 16 ? 0 : (int16_t)(uint16_t)(((uint32_t)(int32_t)x << t) & 0xFFFFu);
    if (t == 0) return x;
    if (t <= -15) return 0;
    return (int16_t)(x >= 0 ? x >> -t : -((-(x + 1)) >> -t) - 1);
}

int16_t util_bfp_align_tables(int16_t a[BFP_ROWS][BFP_A_STRIDE], int16_t ea,
                              const int16_t b[BFP_ROWS][BFP_B_COLS], int16_t eb, int n)
{
    int16_t ma = 0, mb = 0, E, ta, tb, xa, xb;
    int r, j;
    for (r = 0; r < BFP_ROWS; r++)
        for (j = 0; j < BFP_B_COLS; j++)
            if (b[r][j] > mb) mb = b[r][j];
    for (r = 0; r < BFP_ROWS; r++)
        for (j = 0; j < n; j++)
            if (a[r][BFP_A_DATA + j] > ma) ma = a[r][BFP_A_DATA + j];
    if (mb == 0) {
        for (r = 0; r < BFP_ROWS; r++)
            for (j = 0; j < BFP_B_COLS; j++) a[r][j] = 0;
        return ma != 0 ? ea : 0;
    }
    if (ma == 0) {
        for (r = 0; r < BFP_ROWS; r++)
            for (j = 0; j < BFP_B_COLS; j++) a[r][j] = b[r][j];
        return eb;
    }
    xa = (int16_t)(uint16_t)((uint16_t)ea - (uint16_t)norm_s(ma));
    xb = (int16_t)(uint16_t)((uint16_t)eb - (uint16_t)norm_s(mb));
    E = xa > xb ? xa : xb;
    ta = (int16_t)(uint16_t)((uint16_t)ea - (uint16_t)E);
    tb = (int16_t)(uint16_t)((uint16_t)eb - (uint16_t)E);
    for (r = 0; r < BFP_ROWS; r++)
        for (j = 0; j < BFP_B_COLS; j++) a[r][j] = align(b[r][j], tb);
    for (r = 0; r < BFP_ROWS; r++)
        for (j = 0; j < n; j++) a[r][BFP_A_DATA + j] = align(a[r][BFP_A_DATA + j], ta);
    return E;
}
