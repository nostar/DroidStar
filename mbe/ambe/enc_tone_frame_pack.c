/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_frame_pack.h"
#include "util_fill16.h"
#include "fix_div_s_signed.h"
#include "bits_write_field.h"
#include "tab_tone_f0.h"
#include "tab_tone_harmonics.h"

enum {
    ETF_TYPE_TONE = 3,
    ETF_AMP_FILL = -20480,
    ETF_MARKER = 126, ETF_MARKER_BITS = 7,
    ETF_CODE_BITS = 8, ETF_LEVEL_BITS = 8,
    ETF_DUAL_FIRST = 128, ETF_DUAL_END = 164, ETF_DUAL_FOLD = 160,
    ETF_L_MIN = 9, ETF_L_MAX = 56
};

static int16_t clamp_l(int16_t l) { return l < ETF_L_MIN ? ETF_L_MIN : l; }

void enc_tone_frame_pack(uint16_t p[DP_WORDS], uint16_t **cur, int16_t id, int16_t amp)
{
    int16_t code, level;
    uint16_t mask;

    p[DP_MODE] = ETF_TYPE_TONE;
    p[DP_W1] = (uint16_t)id;
    util_fill16(p + DP_AMP, (uint16_t)ETF_AMP_FILL, DP_NAMP);
    if (id < ETF_DUAL_FIRST || id >= ETF_DUAL_END) {
        int16_t l = (int16_t)(id >> 4);
        int16_t den = (int16_t)(uint16_t)((uint32_t)(l + 1) << 8);
        p[DP_F0] = (uint16_t)fix_div_s_signed((int32_t)((uint32_t)id << 20), den);
        p[DP_L] = (uint16_t)clamp_l((int16_t)(l + 1));
        p[DP_AMP + l] = (uint16_t)amp;
        mask = (uint16_t)(1u << (l >> 3));
        code = (int16_t)(id + 32);
    } else {
        int16_t k = (int16_t)(id - ETF_DUAL_FIRST), h1, h2;
        if (id >= ETF_DUAL_FOLD) k = (int16_t)(k - 16);
        h1 = tab_tone_harmonics[2 * k];
        h2 = tab_tone_harmonics[2 * k + 1];
        p[DP_F0] = (uint16_t)tab_tone_f0[k];
        p[DP_L] = (uint16_t)(h2 + 1 > ETF_L_MAX ? ETF_L_MAX : clamp_l((int16_t)(h2 + 1)));
        p[DP_AMP - 1 + h1] = (uint16_t)amp;
        p[DP_AMP - 1 + h2] = (uint16_t)amp;
        mask = (uint16_t)((1u << (h1 >> 3)) | (1u << (h2 >> 3)));
        code = k;
    }
    p[DP_VUV] = 0;
    p[DP_VUV + 1] = mask;

    level = (int16_t)(((int32_t)amp * 544) >> 16);
    if (level >= 256) level = 255;
    else if (level < 0) level = 0;
    bits_write_field(cur, ETF_MARKER_BITS, ETF_MARKER);
    *cur += ETF_GAP_N;
    bits_write_field(cur, ETF_CODE_BITS, (uint16_t)code);
    bits_write_field(cur, ETF_LEVEL_BITS, (uint16_t)level);
}
