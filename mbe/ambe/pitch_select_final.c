/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_select_final.h"

#define NEED(bit) do { if (!(known & (1u << (bit)))) return (bit); } while (0)

static int16_t sub16(int32_t a, int32_t b) { return (int16_t)(uint16_t)((uint32_t)(a - b) & 0xFFFFu); }
static int16_t abs16sat(int16_t x) { return x >= 0 ? x : x == -32768 ? 32767 : (int16_t)-x; }

static int64_t s32(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (u & 0x80000000u) ? (int64_t)u - 0x100000000ll : (int64_t)u;
}

static int16_t clamp(int16_t v) { return v > 27594 ? 27594 : v < 4217 ? 4217 : v; }

int pitch_select_final_step(const int16_t val[PSF_CANDS], const int16_t score[PSF_CANDS], unsigned known,
                            int16_t prev, int16_t i, int16_t j, int16_t *out)
{
    const int S = PSF_CANDS;
    int k, best;
    if (i > 0) {
        int16_t sp;
        NEED(S + i - 1);
        sp = score[i - 1];
        if (sp < 6554) {
            NEED(S + i);
            if ((int32_t)sp * 2 < score[i]) {
                NEED(S + i + 1);
                if ((int32_t)sp * 2 < score[i + 1]) {
                    int64_t d, m;
                    NEED(i - 1);
                    NEED(i);
                    d = s32((int64_t)val[i] * 65536 - (int64_t)val[i - 1] * 32768);
                    m = s32(d < 0 ? -d : d);
                    if (m < (int64_t)val[i - 1] * 8192) {
                        *out = clamp((int16_t)(uint16_t)((uint32_t)(val[i] * 2) & 0xFFFFu));
                        return -1;
                    }
                }
            }
        }
    }
    NEED(S + i);
    if (score[i] < 13108) { NEED(i); *out = clamp(val[i]); return -1; }
    NEED(S + j);
    if (score[j] < 13107) { NEED(j); *out = clamp(val[j]); return -1; }
    best = 0;
    NEED(S + 0);
    for (k = 1; k < S; k++) {
        NEED(S + k);
        if (score[k] < score[best]) best = k;
    }
    if (score[best] < 13107) { NEED(best); *out = clamp(val[best]); return -1; }
    best = 0;
    NEED(0);
    for (k = 1; k < S; k++) {
        NEED(k);
        if (abs16sat(sub16(val[k], prev)) < abs16sat(sub16(val[best], prev))) best = k;
    }
    *out = clamp(val[best]);
    return -1;
}

int16_t pitch_select_final(const int16_t val[PSF_CANDS], const int16_t score[PSF_CANDS],
                           int16_t prev, int16_t i, int16_t j)
{
    int16_t out = 0;
    pitch_select_final_step(val, score, 0x3FFu, prev, i, j, &out);
    return out;
}
