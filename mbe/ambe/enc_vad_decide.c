/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_decide.h"
#include "clean.h"

static int16_t wrap16(int32_t x)
{
    return (int16_t)(uint16_t)(uint32_t)x;
}

static int popcount18(int16_t h)
{
    int i, n = 0;
    for (i = 0; i < 18; i++) n += (h >> (i < 15 ? i : 15)) & 1;
    return n;
}

int16_t enc_vad_decide(int16_t *metric, int16_t ref, int16_t energy, int16_t noise,
                       int16_t adapt, int16_t history, int16_t frames)
{
    uint32_t acc = (uint32_t)(uint16_t)*metric << 16, thr;
    int16_t d, r16 = wrap16((int32_t)((uint32_t)(uint16_t)ref << 8));
    int32_t p;
    if (!(r16 <= -23040 || r16 < energy)) {
        d = wrap16((int32_t)energy - noise);
        if (frames < 8) thr = 14336u << 16;
        else if (d > -5120 && ((history & 1) || wrap16((int32_t)noise - adapt) < 2048))
            thr = (2457u << 16) | 0x8000u;
        else if (d > -5120) thr = 4096u << 16;
        else if (d > -7680) {
            p = fix_mpy_32_16(-65536 | 13110, (int16_t)(d + 7680));
            thr = (uint32_t)p + (6144u << 16);
        } else if (d > -10240) {
            p = fix_mpy_32_16(-65536 | 13108, (int16_t)(d + 10240));
            thr = (uint32_t)(p >> 1) + (7168u << 16);
        } else if (d > -12800 && popcount18(history) >= 2) {
            p = fix_mpy_32_16(-65536 | 13110, (int16_t)(d + 12800));
            thr = ((uint32_t)p << 2) + (15360u << 16);
        } else thr = 7168u << 16;
        acc -= thr;
    }
    *metric = (int16_t)(uint16_t)(acc >> 16);
    return *metric > 0 ? 1 : 0;
}
