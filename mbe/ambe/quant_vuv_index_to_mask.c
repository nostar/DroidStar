/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "quant_vuv_index_to_mask.h"
#include "tab_vuv_sizes.h"
#include "tab_vuv_patterns.h"
#include "tab_vuv_mask4.h"
#include "tab_vuv_mask5.h"
#include "tab_vuv_mask6.h"
#include "tab_vuv_mask8.h"

int quant_vuv_index_to_mask(uint32_t *mask, uint32_t *pattern, int16_t sel, int16_t mode,
                            int16_t size_mode, int16_t idx, uint32_t prev)
{
    int16_t n, k;
    if (sel == 2) { *mask = 0; *pattern = 0; return 0; }
    if (size_mode < 6 || size_mode > 9) return 1;
    n = tab_vuv_sizes[size_mode - 6];
    if (idx < n) {
        k = size_mode == 6 ? (int16_t)(uint16_t)(((uint32_t)(uint16_t)idx << 1) & 0xFFFFu) : idx;
        if (k < 0 || 2 * k + 1 >= TAB_VUV_PATTERNS_N) return 1;
        *pattern = tab_vuv_patterns[2 * k];
        *mask = tab_vuv_patterns[2 * k + 1];
        return 0;
    } else {
        int t = (int16_t)(uint16_t)((uint32_t)(idx - n) & 0xFFFFu), size;
        const uint16_t *tab;
        uint32_t w, x;
        switch (mode) {
        case 4: tab = tab_vuv_mask4; size = TAB_VUV_MASK4_N; break;
        case 5: tab = tab_vuv_mask5; size = TAB_VUV_MASK5_N; break;
        case 6: tab = tab_vuv_mask6; size = TAB_VUV_MASK6_N; break;
        case 8: tab = tab_vuv_mask8; size = TAB_VUV_MASK8_N; break;
        default: return 1;
        }
        if (t < 0 || t >= size) return 1;
        w = tab[t];
        x = w ^ prev;
        *mask = (w & prev) | ((x << 2) & x);
        *pattern = w;
        return 0;
    }
}
