/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_detect_single.h"
#include "fix_vec_max_idx32.h"
#include "fix_sum32_norm_log2n.h"
#include "enc_tone_level_log2.h"
#include "fix_bfp_32to16.h"
#include "enc_tone_peak_narrow_test.h"

enum {
    SUM_HALF = 3,
    BFP_HALF = 2,
    SMOOTH_NEW = 8192,
    SMOOTH_OLD = 57342,
    IDX_HIGH = 18, IDX_MID = 10,
    DIFF_HIGH = 6803, DIFF_MID = 8504, DIFF_LOW = 9865
};

static int16_t wsub(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a - (uint16_t)b); }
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

int enc_tone_detect_single_active(int16_t prev)
{
    return prev == ETDS_NONE || (prev >= ETDS_FIRST && prev <= ETDS_LAST);
}

int16_t enc_tone_detect_single_peak(const int32_t spec[ETDS_BINS])
{
    int32_t m;
    return (int16_t)(fix_vec_max_idx32(spec + ETDS_FIRST, ETDS_LAST - ETDS_FIRST + 1, &m) + ETDS_FIRST);
}

int enc_tone_detect_single_smooths(int16_t prev, int16_t idx)
{
    int16_t d = wsub(idx, prev);
    return prev >= ETDS_FIRST && (d < 0 ? -(int32_t)d : d) < 2;
}

int16_t enc_tone_detect_single(const int32_t spec[ETDS_BINS], int16_t spec_exp, int16_t level_offset,
                               int16_t total_m, int16_t total_exp, int16_t state[ETDS_STATE],
                               int16_t *tone_idx, int16_t level[2])
{
    int16_t prev = state[4], idx, e1, m1, l1, l2, n, ew, diff, y[2 * BFP_HALF + 1];
    int32_t a;

    if (!enc_tone_detect_single_active(prev)) return 0;
    idx = enc_tone_detect_single_peak(spec);

    e1 = spec_exp;
    m1 = hi16((uint32_t)fix_sum32_norm_log2n(spec + idx - SUM_HALF, 2 * SUM_HALF + 1, &e1));
    l1 = enc_tone_level_log2(m1, e1, level_offset);

    a = (int32_t)(((uint32_t)(uint16_t)total_m << 16) - sfts32((int32_t)m1 * 65536, wsub(e1, total_exp)));
    if (a < 0) a = a == INT32_MIN ? INT32_MAX : -a;
    n = (int16_t)norm32(a);
    l2 = enc_tone_level_log2(hi16((uint32_t)a << n), wsub(total_exp, n), level_offset);

    if (enc_tone_detect_single_smooths(prev, idx)) {
        l1 = smooth(l1, state[11]);
        l2 = smooth(l2, state[12]);
    }

    diff = wsub(l1, l2);
    if (idx > IDX_HIGH) { if (diff < DIFF_HIGH) return 0; }
    else if (diff < DIFF_MID) return 0;
    else if (idx <= IDX_MID && diff < DIFF_LOW) return 0;

    ew = spec_exp;
    fix_bfp_32to16(y, spec + idx - BFP_HALF, 2 * BFP_HALF + 1, &ew);
    if (!enc_tone_peak_narrow_test(y, m1, e1, ew)) return 0;

    level[0] = l1;
    level[1] = l1;
    state[12] = l2;
    state[11] = l1;
    *tone_idx = idx;
    return 1;
}
