/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_tone_frame_unpack.h"
#include "bits_read_field.h"
#include "util_fill16.h"
#include "fix_div_s_signed.h"
#include "dec_params_copy_core.h"
#include "tab_tone_f0.h"
#include "tab_tone_harmonics.h"

enum {
    DTF_TYPE_TONE = 3,
    DTF_AMP_FILL = -20480,
    DTF_FIELD_BITS = 8,
    DTF_AMP_GAIN = 30840,
    DTF_HYST_HI = 64950,
    DTF_HYST_LO = 20480,
    DTF_L_MIN = 9, DTF_L_MAX = 56,
    DTF_AMP_MIN = -20480, DTF_SINGLE_AMP_MAX = 30719, DTF_DUAL_AMP_MAX = 28671
};

int16_t dec_tone_id_map(int16_t field)
{
    if (field < 0) return -1;
    if (field < 16) return (int16_t)(field + 128);
    if (field < 20) return (int16_t)(field + 144);
    if (field < 37 || field > 154) return -1;
    return (int16_t)(field - 32);
}

static int16_t clamp_l(int16_t l1)
{
    return l1 < DTF_L_MIN ? DTF_L_MIN : l1;
}

static int16_t clamp_amp(int16_t a, int16_t max)
{
    return a > max ? max : a < DTF_AMP_MIN ? DTF_AMP_MIN : a;
}

static int16_t single_l(int16_t id, int16_t prev)
{
    int16_t l = (int16_t)(id >> 4), d;
    int32_t f, t;
    if (prev <= 0) return l;
    d = (int16_t)(prev - l);
    if (d < 0) d = (int16_t)-d;
    if (d >= 2) return l;
    f = (int32_t)id << 20;
    t = (int32_t)(prev + 1) << 8;
    if (f - t * DTF_HYST_HI < 0 && f - t * DTF_HYST_LO > 0) return prev;
    return l;
}

int16_t dec_tone_frame_unpack(uint16_t p[DP_WORDS], uint16_t dst[DP_WORDS], int16_t *prev_l,
                              const uint16_t **cur)
{
    int16_t field = (int16_t)bits_read_field(cur, DTF_FIELD_BITS);
    int16_t a = (int16_t)bits_read_field(cur, DTF_FIELD_BITS);
    int16_t amp = (int16_t)(uint16_t)(((int32_t)DTF_AMP_GAIN * a) >> 8);
    int16_t id = dec_tone_id_map(field), ret = 0;

    util_fill16(p + DP_AMP, (uint16_t)DTF_AMP_FILL, DP_NAMP);
    p[DP_MODE] = DTF_TYPE_TONE;
    if (id >= 5 && id <= 122) {
        int16_t l = single_l(id, *prev_l);
        int16_t den = (int16_t)(uint16_t)((uint32_t)(l + 1) << 8);
        p[DP_F0] = (uint16_t)fix_div_s_signed((int32_t)((uint32_t)id << 20), den);
        p[DP_L] = (uint16_t)(l >= DTF_L_MAX ? DTF_L_MAX : clamp_l((int16_t)(l + 1)));
        p[DP_AMP + l] = (uint16_t)clamp_amp(amp, DTF_SINGLE_AMP_MAX);
        p[DP_W1] = (uint16_t)id;
        p[DP_VUV] = 0;
        p[DP_VUV + 1] = (uint16_t)l;
        *prev_l = l;
    } else if (id >= 128) {
        int16_t k = (int16_t)(id - 128);
        int16_t h1 = tab_tone_harmonics[2 * k], h2 = tab_tone_harmonics[2 * k + 1];
        int16_t vuv = (int16_t)(uint16_t)((uint16_t)h2 + ((uint16_t)h1 << 8));
        int16_t ac = clamp_amp(amp, DTF_DUAL_AMP_MAX);
        p[DP_F0] = (uint16_t)tab_tone_f0[k];
        p[DP_L] = (uint16_t)(h2 + 1 > DTF_L_MAX ? DTF_L_MAX : clamp_l((int16_t)(h2 + 1)));
        p[DP_AMP - 1 + h1] = (uint16_t)ac;
        p[DP_AMP - 1 + h2] = (uint16_t)ac;
        p[DP_W1] = (uint16_t)id;
        p[DP_VUV] = vuv < 0 ? 0xFFFFu : 0;
        p[DP_VUV + 1] = (uint16_t)vuv;
        *prev_l = -1;
    } else {
        *prev_l = -1;
        ret = 1;
    }
    dec_params_copy_core(dst, p);
    return ret;
}
