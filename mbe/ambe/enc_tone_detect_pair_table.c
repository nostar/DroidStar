/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_detect_pair_table.h"
#include "tab_tone_pair_ranges.h"
#include "enc_tone_pair_select.h"
#include "fix_sum32_norm_log2n.h"
#include "enc_tone_level_log2.h"
#include "fix_bfp_32to16.h"
#include "enc_tone_peak_narrow_test.h"

enum {
    PAIR_WIN = 5,
    SPAN_EXTRA = 7,
    NARROW_SPAN = 4,
    BFP_HALF = 2,
    SMOOTH_NEW = 8192,
    SMOOTH_OLD = 57342,
    DIFF_MIN = 9184,
    LEVEL_BIAS = 1024
};

static int16_t wsub(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a - (uint16_t)b); }
static int16_t wadd(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a + (uint16_t)b); }
static int16_t hi16(uint32_t v) { return (int16_t)(uint16_t)(v >> 16); }

static uint32_t sfts32(int32_t v, int16_t count)
{
    int n = count > 31 ? 31 : count < -32 ? -32 : count;
    if (n >= 0) return (uint32_t)v << n;
    if (n <= -31) return v < 0 ? 0xFFFFFFFFu : 0u;
    return (uint32_t)(v >= 0 ? v >> -n : ~((~v) >> -n));
}

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

static int16_t smooth(int16_t now, int16_t old)
{
    int64_t v = (int64_t)now * SMOOTH_NEW + (int64_t)old * SMOOTH_OLD + 0x8000;
    return hi16((uint32_t)(uint64_t)v);
}

int enc_tone_detect_pair_table_selects(int16_t prev)
{
    return prev < ETDP_ID_BASE || prev >= ETDP_ID_BASE + 4;
}

int16_t enc_tone_detect_pair_table_index(int16_t prev, const int32_t spec[ETDP_BINS])
{
    int32_t sel[ETPS_BINS];
    int i;
    if (!enc_tone_detect_pair_table_selects(prev)) return wsub(prev, ETDP_ID_BASE);
    for (i = 0; i < ETPS_BINS; i++) sel[i] = spec[i];
    return enc_tone_pair_select(sel);
}

void enc_tone_detect_pair_table_bins(int16_t k, int16_t *lo, int16_t *hi)
{
    *lo = tab_tone_pair_ranges[2 * k];
    *hi = tab_tone_pair_ranges[2 * k + 1];
}

static void side_levels(const int32_t *spec, int16_t e, int16_t lo, int16_t hi, int16_t *h1, int16_t *h2)
{
    int16_t e1 = e, e2 = e, mx;
    int32_t s1 = fix_sum32_norm_log2n(spec + lo, PAIR_WIN, &e1);
    int32_t s2 = fix_sum32_norm_log2n(spec + hi, PAIR_WIN, &e2);
    mx = e1 > e2 ? e1 : e2;
    *h1 = hi16(sfts32(s1, wsub(e1, mx)));
    *h2 = hi16(sfts32(s2, wsub(e2, mx)));
}

int enc_tone_detect_pair_table_balanced(const int32_t spec[ETDP_BINS], int16_t spec_exp, int16_t lo, int16_t hi)
{
    int16_t h1, h2;
    side_levels(spec, spec_exp, lo, hi, &h1, &h2);
    return !((int32_t)h2 * 32768 < (int32_t)h1 * 8192) && !((int32_t)h1 * 32768 < (int32_t)h2 * 8192);
}

int16_t enc_tone_detect_pair_table(const int32_t spec[ETDP_BINS], int16_t spec_exp, int16_t level_offset,
                                   int16_t total_m, int16_t total_exp, int16_t state[ETDP_STATE],
                                   int16_t *tone_idx, int16_t level[2])
{
    int16_t prev = state[4], k, lo, hi, span, e3, m3, l1, l2, n, id, lv;
    int32_t a;

    k = enc_tone_detect_pair_table_index(prev, spec);
    enc_tone_detect_pair_table_bins(k, &lo, &hi);
    if (!enc_tone_detect_pair_table_balanced(spec, spec_exp, lo, hi)) return 0;

    span = wsub(hi, lo);
    e3 = spec_exp;
    m3 = hi16((uint32_t)fix_sum32_norm_log2n(spec + lo - 1, wadd(span, SPAN_EXTRA), &e3));
    l1 = enc_tone_level_log2(m3, e3, level_offset);

    a = (int32_t)(((uint32_t)(uint16_t)total_m << 16) - sfts32((int32_t)m3 * 65536, wsub(e3, total_exp)));
    if (a < 0) a = a == INT32_MIN ? INT32_MAX : -a;
    n = (int16_t)norm32(a);
    l2 = enc_tone_level_log2(hi16((uint32_t)a << n), wsub(total_exp, n), level_offset);

    id = wadd(k, ETDP_ID_BASE);
    if (id == prev) {
        l1 = smooth(l1, state[11]);
        l2 = smooth(l2, state[12]);
    }
    if (wsub(l1, l2) < DIFF_MIN) return 0;

    if (span < NARROW_SPAN) {
        int16_t y[2 * BFP_HALF + 1], ew = spec_exp, c;
        int32_t v = (int32_t)wadd(lo, hi) + 4;
        c = wadd((int16_t)((v >> 15) & 1), (int16_t)(uint16_t)(v & 0xFFFF));
        c = (int16_t)(c >= 0 ? c >> 1 : -((-(c + 1)) >> 1) - 1);
        fix_bfp_32to16(y, spec + c - BFP_HALF, 2 * BFP_HALF + 1, &ew);
        if (enc_tone_peak_narrow_test(y, m3, e3, ew) == 1) return 0;
    }

    lv = wsub(l1, LEVEL_BIAS);
    *tone_idx = id;
    level[0] = lv;
    level[1] = lv;
    state[12] = l2;
    state[11] = l1;
    return 1;
}
