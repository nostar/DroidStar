/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "vuv_band_measure_combine.h"
#include "fix_div_norm.h"

static int64_t w40(int64_t v)
{
    uint64_t u = (uint64_t)v & 0xFFFFFFFFFFull;
    return (u & 0x8000000000ull) ? (int64_t)u - ((int64_t)1 << 40) : (int64_t)u;
}

static int64_t s32(int64_t v) { return (int64_t)(int32_t)(uint32_t)((uint64_t)v & 0xFFFFFFFFu); }

static int64_t asr(int64_t v, int n)
{
    if (v >= 0) return (int64_t)((uint64_t)v >> n);
    return -(int64_t)(((uint64_t)(-(v + 1))) >> n) - 1;
}

static int64_t sftsx(int64_t v, int16_t t, int sat)
{
    int n = t > 31 ? 31 : t < -32 ? -32 : t;
    v = s32(v);
    if (n < 0) return asr(v, -n);
    if (sat && v > (int64_t)(0x7FFFFFFF >> n)) return 0x7FFFFFFF;
    if (sat && v < -((int64_t)1 << (31 - n))) return -(int64_t)0x80000000ll;
    return w40((int64_t)((uint64_t)v << n));
}
static int64_t sfts(int64_t v, int16_t t) { return sftsx(v, t, 0); }

static int16_t expo(int64_t v)
{
    int n = 0;
    if (v == 0) return 0;
    while (n < 39 && ((v >> (38 - n)) & 1) == ((v >> 39) & 1)) n++;
    return (int16_t)(n - 8);
}

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }
static int16_t add16(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a + (uint16_t)b); }
static int16_t sub16(int16_t a, int16_t b) { return (int16_t)(uint16_t)((uint16_t)a - (uint16_t)b); }

static int64_t bf_add(int64_t x, int16_t ex, int64_t y, int16_t ey, int16_t *e)
{
    int16_t nx = expo(x), ny = expo(y);
    int16_t fx = sub16(ex, nx), fy = sub16(ey, ny);
    int16_t E = add16(fx > fy ? fx : fy, 1);
    int64_t yy = sfts(sfts(y, ny), sub16(fy, E));
    *e = E;
    return w40(sfts(sfts(x, nx), sub16(fx, E)) + yy);
}

void vuv_band_measure_combine(int16_t out[VUV_BANDS], int16_t out_e[VUV_BANDS],
                              const int16_t ma[VUV_BANDS], const int16_t mb[VUV_BANDS],
                              const int16_t wa[VUV_BANDS], int16_t wa_exp,
                              const int16_t wb[VUV_BANDS], int16_t wb_exp, int16_t gain)
{
    int i;
    uint16_t any = 0;
    for (i = 0; i < 3; i++) {
        out[i] = ma[i] < mb[i] ? ma[i] : mb[i];
        out_e[i] = hi16(2 * (int64_t)wa[i] * gain);
    }
    for (i = 3; i < VUV_BANDS; i++) {
        int16_t de, ne, k, dm;
        int64_t den = bf_add((int64_t)wb[i] * 65536, wb_exp, (int64_t)wa[i] * 65536, wa_exp, &de);
        int64_t num;
        k = expo(s32(den));
        de = sub16(de, k);
        dm = hi16(sfts(den, k));
        num = bf_add(2 * (int64_t)mb[i] * wb[i], wb_exp, 2 * (int64_t)ma[i] * wa[i], wa_exp, &ne);
        k = expo(s32(num));
        num = sfts(num, k);
        ne = sub16(ne, k);
        if (dm == 0) out[i] = 32767;
        else {
            int16_t qe, q = fix_div_norm((int32_t)num, dm, ne, de, &qe);
            out[i] = hi16(sftsx((int64_t)q * 65536, qe, 1));
        }
        out_e[i] = hi16(2 * (int64_t)wa[i] * gain);
    }
    for (i = 0; i < VUV_BANDS; i++) any |= (uint16_t)out_e[i];
    if (!any)
        for (i = 0; i < VUV_BANDS; i++) out_e[i] = 1;
}
