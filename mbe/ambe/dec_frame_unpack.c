/* SPDX-License-Identifier: GPL-3.0-or-later */

#include <string.h>
#include "dec_frame_unpack.h"
#include "clean.h"
#include "util_param_fields_xfer.h"
#include "dec_frame_params.h"
#include "dec_tone_params_setup.h"
#include "dec_params_copy.h"
#include "dec_repeat_count_inc.h"

enum { SRC_NONE = 0, SRC_REPEAT = DFU_REPEAT_SRC, SRC_MUTE = DFU_MUTE_SRC };

struct ws {
    uint16_t S[DS_WORDS], P[DP_WORDS], F[DFU_FRAME_WORDS], D[DP_WORDS];
    uint8_t sd[DS_WORDS], pd[DP_WORDS], dd[DP_WORDS];
    int fd, fw;
    struct dfu_masks *m;
    int miss;
};

static void reqs(struct ws *w, int i, int k)
{
    for (; k > 0; k--, i++)
        if (!w->sd[i]) { w->m->sneed[i] = 1; w->miss = 1; }
}

static void reqp(struct ws *w, int i, int k)
{
    for (; k > 0; k--, i++)
        if (!w->pd[i]) { w->m->pneed[i] = 1; w->miss = 1; }
}

static int is_copy_read(int i)
{
    return i != DP_W3 && i != DP_PTR && i != DP_PTR + 1;
}

static int copy_record(struct ws *w, uint16_t *dst, uint8_t *dstd, int base)
{
    uint16_t src[DP_WORDS];
    int i;
    for (i = 0; i < DP_WORDS; i++)
        if (is_copy_read(i)) {
            if (base < 0) reqp(w, i, 1);
            else reqs(w, base + i, 1);
        }
    if (w->miss) return 0;
    memcpy(src, base < 0 ? w->P : &w->S[base], sizeof src);
    dec_params_copy(dst, src);
    for (i = 0; i < DP_WORDS; i++)
        if (i != DP_W3) dstd[i] = 1;
    return 1;
}

static int stage_decode(struct ws *w, int16_t t1, int *bad)
{
    static const int qb = DS_QPARAMS;
    struct dfp_masks dm;
    uint16_t buf[DFU_FRAME_WORDS], q[QP_WORDS];
    int16_t ret = 0;
    uint16_t force;
    int i, rc;

    reqs(w, DFU_FORCE_BAD, 1);
    if (!w->fd) { w->m->fneed = 1; w->miss = 1; }
    if (w->miss) return DFU_NEED;
    force = w->S[DFU_FORCE_BAD];
    util_copy16(buf, w->F, DFU_FRAME_WORDS);
    util_param_fields_xfer(buf, w->F, 0);
    w->fw = 1;

    memset(&dm, 0, sizeof dm);
    memcpy(dm.pvalid, w->pd, sizeof dm.pvalid);
    for (i = 0; i < QP_WORDS; i++) dm.qvalid[i] = w->sd[qb + i];
    dm.nbits = DFP_MAX_BITS;
    memcpy(q, &w->S[qb], sizeof q);
    rc = dec_frame_params(w->P, w->D, q, w->F, t1, &ret, &dm);
    if (rc == DFP_BAD) return DFU_BAD;
    if (rc == DFP_NEED) {
        if (dm.nbits_need > DFP_MAX_BITS) return DFU_BAD;
        for (i = 0; i < DP_WORDS; i++)
            if (dm.pneed[i]) reqp(w, i, 1);
        for (i = 0; i < QP_WORDS; i++)
            if (dm.qneed[i]) reqs(w, qb + i, 1);
        if (!w->miss) return DFU_BAD;
        return DFU_NEED;
    }
    memcpy(&w->S[qb], q, sizeof q);
    for (i = 0; i < DP_WORDS; i++) {
        w->pd[i] |= dm.pdef[i];
        w->dd[i] |= dm.ddef[i];
    }
    for (i = 0; i < QP_WORDS; i++) w->sd[qb + i] |= dm.qdef[i];

    force = (uint16_t)(force | (uint16_t)ret);
    *bad = force == 0 ? 0 : (force & 2u) ? 1 : 2;
    return DFU_OK;
}

static int stage_tone(struct ws *w)
{
    reqs(w, DEC_TONE_AMP, 1);
    reqs(w, DEC_TONE_ID, 1);
    if (w->miss) return DFU_NEED;
    if (dec_tone_params_setup(w->P, (int16_t)w->S[DEC_TONE_AMP], (int16_t)w->S[DEC_TONE_ID])) {
        w->pd[DP_W1] = w->pd[DP_L] = w->pd[DP_F0] = 1;
    }
    w->pd[DP_MODE] = w->pd[DP_VUV] = w->pd[DP_VUV + 1] = 1;
    memset(&w->pd[DP_AMP], 1, DP_NAMP);
    if (!copy_record(w, w->D, w->dd, -1)) return DFU_NEED;
    return DFU_OK;
}

static int stage_source(struct ws *w, int16_t flags, int bad, int *src, int16_t *code)
{
    int rep = 0;
    *src = SRC_NONE;
    if (flags & DFU_F_LOST) *src = SRC_MUTE;
    else if (flags & DFU_F_ERASED) rep = 1;
    else if (bad == 1) *src = SRC_MUTE;
    else if (bad == 2) rep = 1;
    else {
        reqp(w, DP_MODE, 1);
        if (w->miss) return DFU_NEED;
        switch ((int16_t)w->P[DP_MODE]) {
        case 1: *code = 2; break;
        case 2: *code = 0; break;
        case 3: *code = -32766; break;
        default: rep = 1; break;
        }
    }
    if (rep) *src = (w->S[DFU_HIST] & 14u) == 14u ? SRC_MUTE : SRC_REPEAT;
    return DFU_OK;
}

static int repeat_count(struct ws *w)
{
    reqs(w, DS_QPARAMS + QP_REPEAT, 1);
    if (w->miss) return 0;
    dec_repeat_count_inc(&w->S[DS_QPARAMS]);
    return 1;
}

static int run(struct ws *w, int16_t flags, int16_t t1, int16_t *code)
{
    int bad = 0, src = SRC_NONE, rc;

    reqs(w, DFU_HIST, 1);
    if (w->miss) return DFU_NEED;
    w->S[DFU_HIST] = (uint16_t)(w->S[DFU_HIST] << 1);

    if (!(flags & (DFU_F_ERASED | DFU_F_LOST))) {
        rc = stage_decode(w, t1, &bad);
        if (rc != DFU_OK) return rc;
    }

    if (flags & DFU_F_TONE) {
        rc = stage_tone(w);
        if (rc != DFU_OK) return rc;
        *code = -32766;
    } else {
        rc = stage_source(w, flags, bad, &src, code);
        if (rc != DFU_OK) return rc;
        if (src != SRC_NONE) {

            if (!copy_record(w, w->P, w->pd, src)) return DFU_NEED;
            if (!copy_record(w, w->D, w->dd, -1)) return DFU_NEED;
            w->S[DFU_HIST] = (uint16_t)(w->S[DFU_HIST] | 1u);
            if (!repeat_count(w)) return DFU_NEED;
            *code = 32;
            return DFU_OK;
        }
    }

    w->S[DFU_W_3BF] = 0;
    w->sd[DFU_W_3BF] = 1;
    if (!repeat_count(w)) return DFU_NEED;
    return DFU_OK;
}

int dec_frame_unpack(uint16_t st[DS_WORDS], uint16_t frame[DFU_FRAME_WORDS], uint16_t p[DP_WORDS],
                     uint16_t prev[DP_WORDS], int16_t flags, int16_t t1, int16_t *code, struct dfu_masks *m)
{
    struct ws w;
    int16_t c = 0;
    int i, rc;
    memset(&w, 0, sizeof w);
    for (i = 0; i < DS_WORDS; i++) {
        w.S[i] = m->svalid[i] ? st[i] : 0;
        w.sd[i] = m->svalid[i];
    }
    for (i = 0; i < DP_WORDS; i++) {
        w.P[i] = m->pvalid[i] ? p[i] : 0;
        w.pd[i] = m->pvalid[i];
    }
    w.fd = m->fvalid;
    if (w.fd) memcpy(w.F, frame, sizeof w.F);
    w.m = m;
    memset(m->sneed, 0, sizeof m->sneed);
    memset(m->pneed, 0, sizeof m->pneed);
    m->fneed = 0;
    rc = run(&w, flags, t1, &c);
    if (rc != DFU_OK) return rc;
    memcpy(st, w.S, sizeof w.S);
    memcpy(p, w.P, sizeof w.P);
    memcpy(prev, w.D, sizeof w.D);
    if (w.fw) memcpy(frame, w.F, sizeof w.F);
    memcpy(m->sdef, w.sd, sizeof w.sd);
    memcpy(m->pdef, w.pd, sizeof w.pd);
    memcpy(m->prevdef, w.dd, sizeof w.dd);
    m->fdef = w.fw;
    *code = c;
    return DFU_OK;
}
