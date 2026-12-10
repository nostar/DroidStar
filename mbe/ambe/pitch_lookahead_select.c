/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_lookahead_select.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int32_t lo32(int64_t v) { return (int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu); }
static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

static int64_t abs31(int64_t v) { return w40((((uint64_t)v >> 31) & 1u) ? -v : v); }

int pitch_lookahead_choice(int16_t s0, int16_t s2)
{
    if (s0 >= 13108 && s2 < 13107) return LOOKAHEAD_NEXT;
    if (s0 >= 6554 && s2 < (s0 >> 1)) return LOOKAHEAD_NEXT;
    if (s2 >= 13108 && s0 < 13107) return LOOKAHEAD_PREV;
    if (s2 >= 6554 && s0 < (s2 >> 1)) return LOOKAHEAD_PREV;
    return LOOKAHEAD_MIX;
}

void pitch_lookahead_select(int16_t score[3], int16_t val[3])
{
    int16_t s0 = score[0], s2 = score[2];
    int64_t v0, v2;
    switch (pitch_lookahead_choice(s0, s2)) {
    case LOOKAHEAD_PREV: val[1] = val[0]; score[1] = s0; return;
    case LOOKAHEAD_NEXT: val[1] = val[2]; score[1] = s2; return;
    default: break;
    }
    score[1] = hi16(((int64_t)s0 + s2) * 32768);
    v0 = val[0];
    v2 = val[2];
    val[1] = hi16((v0 + v2) * 32768);
    if (score[0] >= 3276) return;
    if (lo32(w40(abs31(v0 * 65536 - v2 * 32768) - 13106 * v0)) < 0) {
        val[1] = hi16(v2 * 16384 + v0 * 32768);
        return;
    }
    if (lo32(w40(abs31(v2 * 65536 - v0 * 32768) - 6552 * v0)) < 0)
        val[1] = hi16(v0 * 32768 + v2 * 65536);
}
