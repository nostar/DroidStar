/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_frame.h"
#include "util_tone_id_class.h"
#include "util_fill16.h"
#include "enc_tone_frame_pack.h"
#include "enc_tone_spec_skirt.h"
#include "quant_pitch_encode.h"
#include "bits_write_field.h"
#include "enc_quant_gain_spectrum.h"
#include "tab_tone_f0.h"
#include "tab_tone_harmonics.h"

#define TONE_ID_DUAL_BASE 128

static int voice_path(int16_t id, int16_t amp, uint16_t p[DP_WORDS], uint16_t q[QP_WORDS], uint16_t hdr[2],
                      uint16_t **cur)
{
    int k = id - TONE_ID_DUAL_BASE;
    int16_t top = (int16_t)(uint16_t)((uint16_t)amp + (uint16_t)ETFR_LEVEL_OFS);
    int16_t h1 = (int16_t)(tab_tone_harmonics[2 * k] - 1), h2 = (int16_t)(tab_tone_harmonics[2 * k + 1] - 1);
    int16_t x = 0, l, idx;

    hdr[0] = 1;
    p[DP_MODE] = 1;
    hdr[1] = 255;
    p[DP_W1] = 255;
    util_fill16(p + DP_AMP, (uint16_t)SKIRT_FLOOR_MIN, DP_NAMP);
    p[DP_F0] = (uint16_t)tab_tone_f0[k];
    p[DP_AMP + h1] = (uint16_t)amp;
    p[DP_AMP + h2] = (uint16_t)amp;
    enc_tone_spec_skirt((int16_t *)(p + DP_AMP), h1, top, ETFR_SKIRT_STEP);
    enc_tone_spec_skirt((int16_t *)(p + DP_AMP), h2, top, ETFR_SKIRT_STEP);
    p[DP_VUV] = (uint16_t)(ETFR_VOICE_VUV >> 16);
    p[DP_VUV + 1] = (uint16_t)ETFR_VOICE_VUV;

    idx = quant_pitch_encode((int16_t)p[DP_MODE], ETFR_PITCH_SHIFT, QPE_L_GAIN_DSTAR,
                             (int16_t *)&p[DP_F0], (int16_t *)&p[DP_L], &x);
    bits_write_field(cur, 7, (uint16_t)idx);
    bits_write_field(cur, 4, ETFR_VUV_CODE);

    l = (int16_t)p[DP_L];
    if (!(h1 < l)) h1 = (int16_t)(uint16_t)((uint16_t)l - 1u);
    if (!(h2 < l)) h2 = (int16_t)(uint16_t)((uint16_t)l - 1u);
    if (enc_quant_gain_spectrum((int16_t *)p, q, 1, h1, h2, cur) < 0) return -1;
    q[QP_W2] = (uint16_t)x;
    return 0;
}

int enc_tone_frame(int16_t id, int16_t amp, uint16_t p[DP_WORDS], uint16_t q[QP_WORDS], uint16_t hdr[2],
                   uint16_t bits[ETFR_FRAME_BITS])
{
    uint16_t *cur = bits;
    int cls = util_tone_id_class(id);

    util_fill16(bits, 0, ETFR_FRAME_BITS);
    if (cls <= 2) {
        enc_tone_frame_pack(p, &cur, id, amp);
        return 0;
    }
    if (cls != 3) return -1;
    return voice_path(id, amp, p, q, hdr, &cur);
}
