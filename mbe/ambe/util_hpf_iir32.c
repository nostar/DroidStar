/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_hpf_iir32.h"

#define M40 0xFFFFFFFFFFull

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & M40;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t g31(int64_t v)
{
    return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu);
}

static int64_t asr(int64_t v, int n)
{
    return v >= 0 ? v >> n : -((-v - 1) >> n) - 1;
}

static int32_t sat32(int64_t v)
{
    return v > INT32_MAX ? INT32_MAX : v < INT32_MIN ? INT32_MIN : (int32_t)v;
}

static int64_t mul32x16(int32_t v, int16_t c)
{
    uint16_t lo = (uint16_t)((uint32_t)v & 0xFFFFu);
    int16_t hi = (int16_t)((uint32_t)v >> 16);
    int64_t a = w40((int64_t)lo * c);
    a = asr(g31(a), 15);
    return w40(a + 2 * (int64_t)hi * c);
}

void util_hpf_iir32(int32_t *y, const int32_t *x, int32_t st[HPF_NSTATE], int n)
{
    int i;
    for (i = 0; i < n; i++) {
        int32_t xi = x[i], u, out;
        int64_t a = w40(asr(xi, 3) - asr(st[HPF_X1], 3));
        a = w40(asr(g31(mul32x16(st[HPF_U1], 30891)), 3) + a);
        u = sat32(w40((uint64_t)g31(a) << 3));
        st[HPF_U1] = u;
        st[HPF_X1] = xi;
        a = w40(a - asr(st[HPF_V1], 2));
        a = w40(a + asr(st[HPF_V2], 3));
        st[HPF_V2] = st[HPF_V1];
        st[HPF_V1] = u;
        a = w40(a + asr(g31(mul32x16(st[HPF_Y1], 31776)), 2));
        a = w40(a - asr(g31(mul32x16(st[HPF_Y2], 30895)), 3));
        st[HPF_Y2] = st[HPF_Y1];
        out = sat32(w40((uint64_t)g31(a) << 3));
        st[HPF_Y1] = out;
        y[i] = out;
    }
}
