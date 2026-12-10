/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_copy_dir.h"

void util_copy_dir(uint16_t *a, uint16_t *b, int n, int b_to_a)
{
    int i;
    for (i = 0; i < n; i++) {
        if (b_to_a) a[i] = b[i];
        else b[i] = a[i];
    }
}
