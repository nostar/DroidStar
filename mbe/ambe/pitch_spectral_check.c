/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_spectral_check.h"
#include "fix_sum32_norm.h"
#include "fix_one_minus_div.h"

#define REST_K1 59578u
#define REST_K2 6552u

static uint32_t sfts32(int32_t v, int16_t count)
{
    int n = count > 31 ? 31 : count < -32 ? -32 : count;
    if (n >= 0) return (uint32_t)v << n;
    if (n <= -31) return v < 0 ? 0xFFFFFFFFu : 0u;
    return (uint32_t)(v >= 0 ? v >> -n : ~((~v) >> -n));
}

static int16_t hi16(uint32_t v) { return (int16_t)(uint16_t)(v >> 16); }
static int16_t wsub(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a - (uint16_t)b); }

static int mark(uint8_t *used, int first, int n)
{
    int i, nw = 0;
    for (i = 0; i < n; i++) if (!used[first + i]) { used[first + i] = 1; nw = 1; }
    return nw;
}

static int run(const int32_t *spec, int16_t p, int16_t sh, uint8_t *used, int16_t *result)
{
    uint8_t u[PCWE_BINS];
    int32_t start;
    int16_t v1, x1, s1, x3, i1, n1, s2, x4, i2, n2, v2, x2;
    int i;

    if (pitch_comb_window_energy_reads(0x20000, p, sh, u)) return -1;
    if (used) { int nw = 0; for (i = 0; i < PCWE_BINS; i++) if (u[i] && !used[i]) { used[i] = 1; nw = 1; } if (nw) return 1; }
    if (pitch_comb_window_energy(spec, 0x20000, p, sh, &start, &x1, &v1)) return -1;
    if (v1 == 0) { *result = PSC_FAIL; return 0; }

    i1 = hi16((uint32_t)start - sfts32((int32_t)p * 24576, wsub(sh, 7)));
    n1 = wsub(128, i1);
    if (n1 > 0 && i1 < 0) return -1;
    if (used && n1 > 0 && mark(used, i1, n1)) return 1;
    x3 = 0;
    s1 = fix_sum32_norm(n1 > 0 ? spec + i1 : spec, n1, &x3);
    if ((int32_t)(sfts32((int32_t)v1 * 65536, wsub(x1, x3)) - (uint32_t)s1 * REST_K1) <= 0) {
        *result = PSC_FAIL; return 0;
    }

    i2 = hi16(sfts32((int32_t)p * 65536, wsub(sh, 8)) + 0x10000u);
    n2 = wsub(128, i2);
    if (n2 > 0 && i2 < 0) return -1;
    if (used && n2 > 0 && mark(used, i2, n2)) return 1;
    x4 = 0;
    s2 = fix_sum32_norm(n2 > 0 ? spec + i2 : spec, n2, &x4);
    if ((int32_t)(sfts32((int32_t)s1 * 65536, wsub(x3, x4)) - (uint32_t)((int32_t)s2 * (int32_t)REST_K2)) <= 0) {
        *result = PSC_FAIL; return 0;
    }

    if (pitch_comb_window_energy_reads(p, p, sh, u)) return -1;
    if (used) { int nw = 0; for (i = 0; i < PCWE_BINS; i++) if (u[i] && !used[i]) { used[i] = 1; nw = 1; } if (nw) return 1; }
    if (pitch_comb_window_energy(spec, p, p, sh, &start, &x2, &v2)) return -1;
    *result = fix_one_minus_div(v2, x2, s2, x4);
    return 0;
}

int16_t pitch_spectral_check(const int32_t spec[PCWE_BINS], int16_t p, int16_t sh, int *bad)
{
    int16_t r = 0;
    *bad = run(spec, p, sh, (uint8_t *)0, &r) != 0;
    return *bad ? 0 : r;
}

int pitch_spectral_check_reads(const int32_t spec[PCWE_BINS], int16_t p, int16_t sh, uint8_t used[PCWE_BINS])
{
    int16_t r;
    return run(spec, p, sh, used, &r);
}
