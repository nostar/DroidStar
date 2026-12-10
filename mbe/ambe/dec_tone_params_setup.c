/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_tone_params_setup.h"
#include "util_tone_id_class.h"
#include "fix_div_norm.h"
#include "tab_tone_f0.h"
#include "tab_tone_harmonics.h"
#include "clean.h"

#define TONE_AMP_INIT  (-20479)
#define TONE_AMP_MAX   30719
#define TONE_L_MIN     9
#define TONE_L_MAX     56
#define TONE_DUAL_BASE 128

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    if (v == 0) return 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

static uint16_t sfts_hi(int32_t v, int16_t n)
{
    uint32_t r;
    int k = n > 31 ? 31 : n < -32 ? -32 : n;
    if (k >= 0) r = (uint32_t)v << k;
    else r = (uint32_t)(int32_t)((int64_t)v >> -k);
    return (uint16_t)(r >> 16);
}

static void put_dbl(uint16_t p[DP_WORDS], int off, int32_t v)
{
    p[off] = (uint16_t)((uint32_t)v >> 16);
    p[off + 1] = (uint16_t)((uint32_t)v & 0xFFFFu);
}

static void single_tone(uint16_t p[DP_WORDS], int16_t amp, int16_t id)
{
    int16_t l = (int16_t)(id >> 4);
    int32_t den32 = (int32_t)((uint32_t)(l + 1) << 16);
    int32_t num32 = (int32_t)((uint32_t)(uint16_t)id << 16);
    int ed = norm32(den32), en = norm32(num32);
    int16_t e, q;
    q = fix_div_norm((int32_t)((uint32_t)num32 << en),
                     (int16_t)(uint16_t)(((uint32_t)den32 << ed) >> 16),
                     (int16_t)(15 - en), (int16_t)(23 - ed), &e);
    p[DP_F0] = sfts_hi((int32_t)((uint32_t)(uint16_t)q << 16), (int16_t)(uint16_t)((uint16_t)e + 4u));
    p[DP_AMP + l] = (uint16_t)(amp < TONE_AMP_MAX ? amp : TONE_AMP_MAX);
    put_dbl(p, DP_VUV, l);
    p[DP_L] = (uint16_t)(l + 1);
}

static void dual_tone(uint16_t p[DP_WORDS], int16_t amp, int16_t id)
{
    int k = id - TONE_DUAL_BASE;
    int16_t h1 = tab_tone_harmonics[2 * k], h2 = tab_tone_harmonics[2 * k + 1];
    p[DP_F0] = (uint16_t)tab_tone_f0[k];
    p[DP_AMP + h1 - 1] = (uint16_t)amp;
    p[DP_AMP + h2 - 1] = (uint16_t)amp;
    put_dbl(p, DP_VUV, (int16_t)(uint16_t)(((uint16_t)h1 << 8) | (uint16_t)h2));
    p[DP_L] = (uint16_t)h2;
}

int16_t dec_tone_params_setup(uint16_t p[DP_WORDS], int16_t amp, int16_t id)
{
    int cls;
    int16_t L;
    p[DP_MODE] = 3;
    put_dbl(p, DP_VUV, 0);
    util_fill16(p + DP_AMP, (uint16_t)TONE_AMP_INIT, DP_NAMP);
    cls = util_tone_id_class(id);
    if (cls == 0)
        single_tone(p, amp, id);
    else if (cls <= 3)
        dual_tone(p, amp, id);
    else
        return 0;
    p[DP_W1] = (uint16_t)id;
    L = (int16_t)p[DP_L];
    p[DP_L] = (uint16_t)(L > TONE_L_MAX ? TONE_L_MAX : L < TONE_L_MIN ? TONE_L_MIN : L);
    return 1;
}
