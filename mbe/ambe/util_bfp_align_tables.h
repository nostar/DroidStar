/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_UTIL_BFP_ALIGN_TABLES_H
#define CLEAN_UTIL_BFP_ALIGN_TABLES_H

#include <stdint.h>

enum {
    BFP_ROWS = 15,
    BFP_A_FIRST = 26, BFP_A_STRIDE = 26, BFP_A_DATA = 4,
    BFP_B_FIRST = 44, BFP_B_STRIDE = 24, BFP_B_COLS = 4,
    BFP_A_MAXN = BFP_A_STRIDE - BFP_A_DATA
};

int16_t util_bfp_align_tables(int16_t a[BFP_ROWS][BFP_A_STRIDE], int16_t ea,
                              const int16_t b[BFP_ROWS][BFP_B_COLS], int16_t eb, int n);

#endif
