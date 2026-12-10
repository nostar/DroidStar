/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_detect_dtmf.h"
#include "enc_tone_pick_max4.h"
#include "enc_tone_pair_power.h"
#include "enc_tone_dual_check.h"
#include "enc_tone_level_log2.h"
#include "fix_float_gt.h"

static const int16_t dtmf1_lo_pos[4] = { 0x2c9c, 0x3148, 0x3687, 0x3c39 };
static const int16_t dtmf1_hi_pos[4] = { 0x4d60, 0x5581, 0x5e87, 0x6883 };
static const int16_t dtmf1_lo_bin[4] = { 0x0013, 0x0016, 0x0018, 0x001b };
static const int16_t dtmf1_hi_bin[4] = { 0x0024, 0x0028, 0x002c, 0x0031 };
static const int16_t dtmf2_lo_pos[4] = { 0x26c9, 0x2afd, 0x2f96, 0x3479 };
static const int16_t dtmf2_lo_bin[4] = { 0x0010, 0x0012, 0x0015, 0x0017 };
static const int16_t dtmf2_hi_pos[4] = { 0x4352, 0x4a56, 0x52fa, 0x5b7d };
static const int16_t dtmf2_hi_bin[4] = { 0x001f, 0x0022, 0x0026, 0x002b };

struct dtmf_set {
    const int16_t *lo_bin, *lo_pos, *hi_bin, *hi_pos;
    int16_t id_base, tol;
};

static const struct dtmf_set set1 = { dtmf1_lo_bin, dtmf1_lo_pos, dtmf1_hi_bin, dtmf1_hi_pos, 128, 20972 };
static const struct dtmf_set set2 = { dtmf2_lo_bin, dtmf2_lo_pos, dtmf2_hi_bin, dtmf2_hi_pos, 144, 16777 };

struct dtmf_cand {
    int16_t id, pa, pb, m;
    int valid;
};

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

static int32_t half_sum(int16_t pa, int16_t pb)
{
    return (int32_t)pa * 32768 + (int32_t)pb * 32768;
}

static void candidate(const int32_t *spec, const struct dtmf_set *g, int16_t spec_exp, int16_t prev_id,
                      struct dtmf_cand *c)
{
    int32_t mx;
    int16_t lo = enc_tone_pick_max4(spec, g->lo_bin, &mx);
    int16_t hi = enc_tone_pick_max4(spec, g->hi_bin, &mx);
    c->m = enc_tone_pair_power(spec + g->lo_bin[lo], spec + g->hi_bin[hi], spec_exp, &c->pa, &c->pb);
    c->id = (int16_t)(g->id_base + ((lo + 4 * hi) & 15));
    if (c->id == prev_id) {
        c->valid = 1;
    } else {
        struct enc_tone_dual_arg t[2];
        t[0].index = g->lo_bin[lo]; t[0].scale = c->pa; t[0].pos = g->lo_pos[lo];
        t[1].index = g->hi_bin[hi]; t[1].scale = c->pb; t[1].pos = g->hi_pos[hi];
        c->valid = enc_tone_dual_check(spec, t, spec_exp, g->tol, c->m) == 1;
    }
}

static void total_power(const struct dtmf_cand *c, int16_t *mant, int16_t *ex)
{
    int32_t v = half_sum(c->pa, c->pb);
    int n = norm32(v);
    *mant = (int16_t)(uint16_t)(((uint32_t)v << n) >> 16);
    *ex = (int16_t)(uint16_t)((uint16_t)c->m - (uint16_t)n);
}

static int32_t sfts32(int32_t v, int16_t n)
{
    int k = n > 31 ? 31 : n < -32 ? -32 : n;
    if (k >= 0) return (int32_t)((uint32_t)v << k);
    if (k == -32) return v < 0 ? -1 : 0;
    return v >= 0 ? v >> -k : -((-(v + 1)) >> -k) - 1;
}

int16_t enc_tone_detect_dtmf(const int32_t spec[ENC_DTMF_BINS], int16_t spec_exp, int16_t prev_id,
                             int16_t level_off, int16_t gate, int16_t ref_exp,
                             int16_t *id, int16_t level[2])
{
    struct dtmf_cand c1, c2;
    const struct dtmf_cand *c;
    int16_t sh;
    candidate(spec, &set1, spec_exp, prev_id, &c1);
    candidate(spec, &set2, spec_exp, prev_id, &c2);
    if (c1.valid && c2.valid) {
        int16_t m1, e1, m2, e2;
        total_power(&c2, &m2, &e2);
        total_power(&c1, &m1, &e1);
        c = fix_float_gt(m2, e2, m1, e1) ? &c2 : &c1;
    } else if (c1.valid) {
        c = &c1;
    } else if (c2.valid) {
        c = &c2;
    } else {
        return 0;
    }

    if ((int32_t)c->pb * 40960 < (int32_t)c->pa * 4096) return 0;
    if ((int32_t)c->pa * 40960 < (int32_t)c->pb * 4096) return 0;

    sh = (int16_t)(uint16_t)((uint16_t)c->m - (uint16_t)ref_exp + 1u);
    if (sfts32(half_sum(c->pa, c->pb), sh) < (int32_t)gate * 63026) return 0;
    *id = c->id;
    level[0] = enc_tone_level_log2(c->pa, c->m, level_off);
    level[1] = enc_tone_level_log2(c->pb, c->m, level_off);
    return 1;
}
