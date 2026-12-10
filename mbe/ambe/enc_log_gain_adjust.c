/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_log_gain_adjust.h"
#include "fix_pow2_q.h"

enum { ROOM_MAX = 512, POW_Q = 3 };

static int norm32(int32_t v)
{
    uint32_t u = (uint32_t)v, sb = u >> 31;
    int n = 0;
    while (n < 31 && ((u >> (30 - n)) & 1u) == sb) n++;
    return n;
}

int enc_log_gain_factor(int16_t *g, int16_t lvl_m, int16_t lvl_e, int16_t limit,
                                int16_t cap, int16_t used, int16_t used2, int16_t slope)
{
    int32_t n = (int16_t)(uint16_t)((int32_t)lvl_e - 5), v;
    uint32_t t = (uint32_t)(uint16_t)lvl_m << 16;
    int16_t thr, room, nexp;
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n >= 0) t <<= n;
    else if (n == -32) t = (int32_t)t < 0 ? 0xFFFFFFFFu : 0;
    else t = (uint32_t)((int32_t)t >> -n);
    thr = (int16_t)(uint16_t)(t >> 16);
    if (limit >= thr) return 0;
    room = (int16_t)(uint16_t)((int32_t)cap - used - used2);
    if (room <= 0) return 0;
    if (room > ROOM_MAX) room = ROOM_MAX;
    v = 2 * (int32_t)slope * room;
    if (v == 0) {
        nexp = (int16_t)0x8000;
    } else {
        int sh = norm32(v);
        nexp = (int16_t)-sh;
        v = (int32_t)((uint32_t)v << sh);
    }
    *g = fix_pow2_q((int16_t)(uint16_t)((uint32_t)v >> 16), (int16_t)(uint16_t)((uint32_t)(uint16_t)nexp + 8u), POW_Q);
    return 1;
}

void enc_log_gain_adjust(int16_t *w, int16_t lvl_m, int16_t lvl_e, int16_t limit,
                                 int16_t cap, int16_t used, int16_t used2, int16_t slope)
{
    int16_t g;
    int64_t p;
    if (!enc_log_gain_factor(&g, lvl_m, lvl_e, limit, cap, used, used2, slope)) return;
    p = (int64_t)(int32_t)(uint32_t)(2 * (int64_t)*w * g) * 8;
    if (p > 0x7FFFFFFF) p = 0x7FFFFFFF;
    if (p < -(int64_t)0x80000000ll) p = -(int64_t)0x80000000ll;
    *w = (int16_t)(uint16_t)((uint32_t)p >> 16);
}
