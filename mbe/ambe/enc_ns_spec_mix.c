/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_ns_spec_mix.h"
#include "fix_bfp_32to16.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t g31(int64_t v) { return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu); }

static int64_t asr(int64_t v, int n) { return v >= 0 ? v >> n : -((-v - 1) >> n) - 1; }

static int count(int16_t t) { return t > 31 ? 31 : t < -32 ? -32 : t; }

static int64_t sfts(int64_t v, int n)
{
    v = g31(v);
    return n >= 0 ? w40((int64_t)((uint64_t)v << n)) : asr(v, -n);
}

static int16_t sub16(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a - (uint16_t)b); }

int16_t enc_ns_spec_mix(int16_t x[NSM_BINS], const int16_t y[NSM_BINS], int16_t ex, int16_t ey,
                                int sum, int mix)
{
    int32_t buf[NSM_BINS];
    int16_t d = sub16(ey, ex), e;
    int i, any = 0;
    if (!sum && !mix) return ex;
    if (!sum) {
        int16_t t2 = sub16(d, 2);
        if (t2 >= 0) {
            int sx = count(sub16(sub16(ex, ey), 1));
            e = (int16_t)(uint16_t)((uint16_t)ey + 1u);
            for (i = 0; i < NSM_BINS; i++) {
                int64_t a0 = sfts((int64_t)x[i] * 65536, sx);
                int64_t a1 = sfts((int64_t)y[i] * 0xAAAA, -2);
                if ((int32_t)a1 < (int32_t)a0)
                    a0 = w40(sfts((int64_t)x[i] * 0xE666, sx) + sfts((int64_t)y[i] * 0xCCCC, -4));
                buf[i] = (int32_t)(uint32_t)((uint64_t)a0 & 0xFFFFFFFFu);
            }
        } else {
            int sy = count(t2), sy2 = count(sub16(t2, 2));
            e = (int16_t)(uint16_t)((uint16_t)ex + 1u);
            for (i = 0; i < NSM_BINS; i++) {
                int64_t a0 = sfts((int64_t)x[i] * 65536, -1);
                int64_t a1 = sfts((int64_t)y[i] * 0xAAAA, sy);
                if ((int32_t)a1 < (int32_t)a0)
                    a0 = w40(sfts((int64_t)x[i] * 0xE666, -1) + sfts((int64_t)y[i] * 0xCCCC, sy2));
                buf[i] = (int32_t)(uint32_t)((uint64_t)a0 & 0xFFFFFFFFu);
            }
        }
    } else {
        int16_t t2 = sub16(d, 3);
        if (t2 >= 0) {
            int sx = count(sub16(sub16(ex, ey), 1));
            e = (int16_t)(uint16_t)((uint16_t)ey + 1u);
            for (i = 0; i < NSM_BINS; i++) {
                int64_t a1 = sfts((int64_t)x[i] * 49152, sx);
                int64_t a0 = sfts((int64_t)y[i] * 65536, -3);
                buf[i] = (int32_t)(uint32_t)((uint64_t)w40(a0 + a1) & 0xFFFFFFFFu);
            }
        } else {
            int sy = count(t2);
            e = (int16_t)(uint16_t)((uint16_t)ex + 1u);
            for (i = 0; i < NSM_BINS; i++) {
                int64_t a1 = sfts((int64_t)x[i] * 49152, -1);
                int64_t a0 = sfts((int64_t)y[i] * 65536, sy);
                buf[i] = (int32_t)(uint32_t)((uint64_t)w40(a0 + a1) & 0xFFFFFFFFu);
            }
        }
    }
    fix_bfp_32to16(x, buf, NSM_BINS, &e);
    for (i = 0; i < NSM_BINS; i++) any |= x[i];
    return any ? e : 0;
}
