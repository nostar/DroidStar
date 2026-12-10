/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_comb_window_energy.h"
#include "fix_div_s_l.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t s32(int64_t v)
{
    uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    return (u & 0x80000000u) ? (int64_t)u - 0x100000000ll : (int64_t)u;
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)w40(v) >> 16) & 0xFFFFu); }
static int16_t sub16(int32_t a, int32_t b) { return (int16_t)(uint16_t)((uint32_t)(a - b) & 0xFFFFu); }

static int64_t sfts(int64_t v, int n)
{
    int64_t x = s32(v);
    if (n > 31) n = 31;
    if (n < -32) n = -32;
    if (n < 0) return x >> -n;
    return w40((int64_t)((uint64_t)x << n));
}

static int exp32(int64_t v)
{
    int e = 0;
    while (v >= -((int64_t)1 << 30) && v < ((int64_t)1 << 30)) { v *= 2; e++; }
    return e;
}

static int walk(const int32_t *spec, uint8_t *used, int32_t num, int16_t den, int16_t shift,
                int32_t *start, int16_t *exp, int16_t *value)
{
    int16_t n = (int16_t)(uint16_t)((uint64_t)fix_div_s_l(num, den) & 0xFFFFu);
    int64_t step = sfts((int64_t)den * 512, shift);
    int64_t half = s32(step) >> 1;
    int16_t h = (int16_t)(uint16_t)((uint32_t)(hi16(half) + 1) & 0xFFFFu);
    int cls = h < 2 ? 0 : h <= 2 ? 1 : h <= 4 ? 2 : h <= 8 ? 3 : 4;
    int64_t pos = 0x10000 - (s32(step) >> 2), sum = 0;
    int16_t a, b, cnt;
    long win = 0;
    int i;
    if (half <= 0) return 1;
    if (n > 0) pos = w40(pos + (int64_t)n * step);
    *start = (int32_t)s32(pos);
    a = hi16(pos); pos = w40(pos + half); b = hi16(pos); cnt = sub16(b, a);
    while (b <= 128) {
        if (++win > 65536) return 1;
        if (cnt > 0) {
            if (a < 0 || a + cnt > PCWE_BINS) return 1;
            for (i = a; i < a + cnt; i++) {
                if (spec) sum = w40(sum + (s32(spec[i]) >> cls));
                else used[i] = 1;
            }
        }
        pos = w40(pos + half); a = hi16(pos);
        pos = w40(pos + half); b = hi16(pos); cnt = sub16(b, a);
    }
    if (a < PCWE_BINS) {
        if (a < 0) return 1;
        for (i = a; i < PCWE_BINS; i++) {
            if (spec) sum = w40(sum + (s32(spec[i]) >> cls));
            else used[i] = 1;
        }
    }
    if (s32(sum) == 0) {
        *exp = 0;
        *value = hi16(sum);
    } else {
        int e = exp32(s32(sum));
        *exp = sub16(cls, e);
        *value = hi16(sfts(sum, e));
    }
    return 0;
}

int pitch_comb_window_energy_reads(int32_t num, int16_t den, int16_t shift, uint8_t used[PCWE_BINS])
{
    int32_t st;
    int16_t e, v;
    int i;
    for (i = 0; i < PCWE_BINS; i++) used[i] = 0;
    return walk(0, used, num, den, shift, &st, &e, &v);
}

int pitch_comb_window_energy(const int32_t spec[PCWE_BINS], int32_t num, int16_t den, int16_t shift,
                             int32_t *start, int16_t *exp, int16_t *value)
{
    int32_t st;
    int16_t e, v;
    if (walk(spec, 0, num, den, shift, &st, &e, &v)) return 1;
    *start = st; *exp = e; *value = v;
    return 0;
}
