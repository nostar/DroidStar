/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_state_init.h"
#include "util_fill16.h"
#include "enc_tone_params_init.h"
#include "quant_params_init.h"
#include "enc_vad_frame.h"
#include "enc_subband_mag_frame.h"
#include "enc_tone_pick_detected.h"

static void init_blk_00c(uint16_t *b)
{
    int k;
    b[0x30c] = 21854;
    b[0x30d] = 10486;
    b[0x30e] = 10486;
    for (k = 0; k < 5; k++) {
        b[0x311 + k] = 8192;
        b[0x316 + k] = 32767;
    }

    for (k = 0; k < 5; k++) {
        util_fill16(b + 0x31b + 8 * k, 32767, 8);
        b[0x31b + 80 + k] = 30;
    }
}

static void init_blk_37c(uint16_t *b)
{
    int k;
    for (k = 0; k < 5; k++) {
        b[15 + k] = (uint16_t)-30;
        util_fill16(b + 20 + 8 * k, 32767, 8);
    }
    b[0x3c] = (uint16_t)-32;
}

static void init_vad(uint16_t *v)
{
    int k;
    for (k = 0; k < VAD_NBANDS; k++) {
        int m = -23551 - 1024 * k;
        v[VAD_REC_LVL_M + k] = (uint16_t)(m < -29695 ? -29695 : m);
    }
    util_fill16(v + VAD_REC_LVL_E, 5, VAD_NBANDS);
    util_fill16(v + VAD_REC_TRK_M, 32767, VAD_NBANDS);
    util_fill16(v + VAD_REC_TRK_E, 5, VAD_NBANDS);
    util_fill16(v + VAD_REC_CNT, 300, VAD_NBANDS);
    v[VAD_REC_NOISE] = (uint16_t)-7679;
    v[VAD_REC_ADAPT] = (uint16_t)-11519;
    v[0x20] = 0x000f;
    v[0x21] = 0xa000;
}

static void init_tone(uint16_t *st)
{
    uint16_t *t = st + ENC_ST_TONE;
    int16_t id, amp;
    int k;
    for (k = 0; k < TONE_REC_SLOTS; k++) t[TONE_REC_ID + k] = TONE_NONE;
    for (k = 0; k < 6; k++) t[TONE_REC_LEVEL + k] = (uint16_t)-20479;
    (void)enc_tone_params_init(32, -10, &id, &amp);
    st[ENC_TONE_ID] = (uint16_t)id;
    st[ENC_TONE_AMP] = (uint16_t)amp;
}

void enc_state_init(uint16_t st[ENC_ST_WORDS])
{
    uint16_t q[QP_WORDS];
    int i;
    int16_t a = -90, b = -25;

    util_fill16(st, 0, ENC_ST_WORDS);
    util_fill16(st + ENC_ST_ESM + ESM_EXP, (uint16_t)-15, 7);
    init_blk_00c(st + ENC_ST_BLK_00C);
    init_blk_37c(st + ENC_ST_BLK_37C);
    init_vad(st + ENC_ST_VAD);
    st[ENC_ST_BLK_991] = 8192;
    init_tone(st);
    quant_params_init(q);
    for (i = 0; i < QP_WORDS; i++)
        if (i != QP_W5) st[ENC_ST_QP + i] = q[i];
    st[ENC_ST_W3E2] = (uint16_t)(a > b ? a : b);
}
