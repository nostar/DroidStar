/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_subband_mag_frame.h"
#include "fix_block_normalize16.h"
#include "fix_shl_array.h"

static int16_t w16(int32_t v) { return (int16_t)(uint16_t)((uint32_t)v & 0xFFFFu); }

int16_t enc_subband_mag_steps(int16_t pos, int16_t step, int16_t *len, int16_t *rem)
{
    int16_t p = w16((int32_t)pos + step), nsub = (int16_t)(p >> 3), q8 = w16((int32_t)nsub * 8);
    *rem = w16((int32_t)p - q8);
    *len = w16((int32_t)q8 + 28);
    return nsub;
}

int enc_subband_mag_exp_reads(const int16_t *st, int16_t nsub)
{
    int16_t age[ESM_SLOTS];
    int i, m = 0;
    for (i = 0; i < ESM_SLOTS - 1; i++) {
        age[i] = w16((int32_t)st[ESM_AGE + i + 1] - nsub);
        if (age[i] < 0) age[i] = 0;
    }
    age[ESM_SLOTS - 1] = w16(58 - (int32_t)nsub);
    for (i = 0; i < ESM_SLOTS - 1; i++)
        if (w16((int32_t)age[i + 1] - age[i]) > 0) m |= 1 << i;
    return m;
}

int16_t enc_subband_mag_frame(int16_t *st, int16_t step, const int16_t *win, int32_t acc[SSM_BANDS],
                              int16_t *nsub2, int16_t *bands, int16_t *track)
{
    int16_t x[8 * ESM_MAXSUB + 28 + 1], hist[SSM_HIST];
    int16_t len, rem, nsub, e = 0, cur;
    int i, sh;

    nsub = enc_subband_mag_steps(st[ESM_POS], step, &len, &rem);
    if (nsub < 1 || nsub > ESM_MAXSUB)
        return -1;
    st[ESM_POS] = rem;
    for (i = 0; i < len; i++) x[i] = win[i];
    x[len] = 0;
    for (i = 0; i < ESM_HISTW; i++) hist[i] = st[ESM_HIST + i];
    for (; i < SSM_HIST; i++) hist[i] = 0;

    for (i = 0; i < ESM_SLOTS - 1; i++) {
        int16_t a = w16((int32_t)st[ESM_AGE + i + 1] - nsub);
        st[ESM_AGE + i] = a > 0 ? a : 0;
    }
    st[ESM_AGE + ESM_SLOTS - 1] = w16(58 - (int32_t)nsub);
    for (i = 0; i < ESM_SLOTS - 1; i++)
        st[ESM_EXP + i] = w16((int32_t)st[ESM_AGE + i + 1] - st[ESM_AGE + i]) > 0
                          ? st[ESM_EXP + i + 1] : (int16_t)-32768;

    *nsub2 = w16((int32_t)nsub * 2);
    for (i = 0; i < SSM_BANDS; i++) acc[i] = 0;

    fix_block_normalize16(x, x, len, &e);
    cur = st[ESM_EXP + ESM_SLOTS - 1];
    if (cur < e) {
        sh = w16((int32_t)cur - e);
        if (sh < -32 || sh > 31) return -1;
        fix_shl_array(hist, hist, ESM_HISTW, sh);
    } else if (e < cur) {
        sh = w16((int32_t)e - cur);
        if (sh < -32 || sh > 31) return -1;
        fix_shl_array(x, x, len, sh);
        e = cur;
    }
    st[ESM_EXP + ESM_SLOTS - 1] = e;

    spec_subband_mags(track, bands, acc, hist, x, nsub, e, w16((int32_t)(uint16_t)((uint16_t)e << 1) + 7));
    for (i = 0; i < ESM_HISTW; i++) st[ESM_HIST + i] = hist[i];
    return nsub;
}
