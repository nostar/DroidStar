/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_prba_hoc_to_log_amps.h"
#include "dct_inverse.h"
#include "fix_div_s_signed.h"

static int32_t asr32(int32_t v, int n)
{
    if (v >= 0) return v >> n;
    return -((-(v + 1)) >> n) - 1;
}

static int16_t sat16(int32_t v)
{
    return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
}

static void prba_pairs(int16_t *r)
{
    int i;
    for (i = 0; i < 4; i++) {
        int32_t a = r[2 * i], b = r[2 * i + 1];
        int32_t d = asr32(a - b, 1);
        r[2 * i] = (int16_t)asr32(a + b, 1);
        r[2 * i + 1] = (int16_t)asr32(46340 * d, 16);
    }
}

int32_t spec_prba_hoc_to_log_amps(int16_t *out, int l, int16_t gain, int16_t *prba,
                                  int16_t *t, const int16_t *jlen)
{
    int i, j, off = 0;
    int32_t num;
    int16_t q;

    dct_inverse(prba, 8, 8);
    prba_pairs(prba);

    for (i = 0; i < 4; i++) {
        t[off] = prba[2 * i];
        t[off + 1] = prba[2 * i + 1];
        dct_inverse(t + off, jlen[i], 6);
        off += jlen[i];
    }

    num = 2 * l * gain;
    for (i = 0; i < 4; i++) num -= 2 * (int32_t)prba[2 * i] * jlen[i];

    if (l > 0) {
        q = (int16_t)(uint16_t)((uint64_t)fix_div_s_signed(num, (int16_t)l) & 0xFFFFu);
        for (j = 0; j < l; j++) out[j] = sat16((int32_t)q + t[j]);
    }
    return num;
}
