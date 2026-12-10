/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_chase_least_reliable.h"

#define CHASE_KMAX 4

int fec_chase_least_reliable(uint32_t *masks, const int16_t *soft, int n, int k, int b)
{
    int16_t val[CHASE_KMAX];
    int idx[CHASE_KMAX];
    int16_t start = (int16_t)(1 << b);
    int filled = 0, t, j, p;
    for (j = 0; j < k; j++) val[j] = start;
    for (t = 0; t < n; t++) {
        int16_t x = soft[n - 1 - t];
        uint16_t e = (uint16_t)((uint16_t)(2 * x - (1 << b)) + 1u);
        int16_t r = (int16_t)e;
        if (r < 0 && r != -32768) r = (int16_t)-r;
        for (p = 0; p < k && val[p] <= r; p++)
            ;
        if (p == k) continue;
        for (j = k - 1; j > p; j--) { val[j] = val[j - 1]; idx[j] = idx[j - 1]; }
        val[p] = r;
        idx[p] = t;
        if (filled < k) filled++;
    }
    for (j = 0; j < filled; j++) masks[j] = (uint32_t)1 << idx[j];
    return filled;
}
