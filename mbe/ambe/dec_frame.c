/* SPDX-License-Identifier: GPL-3.0-or-later */

#include <string.h>
#include "dec_frame.h"
#include "dec_frame_unpack.h"
#include "dec_synthesize_frame.h"

struct ws {
    uint16_t S[DS_WORDS], L[DP_WORDS], F[DFU_FRAME_WORDS];
    uint8_t sv[DS_WORDS], lv[DP_WORDS];
    int fv, fw;
    struct dfu_masks dm;
    uint16_t st2[DS_WORDS], p2[DP_WORDS], prev2[DP_WORDS], fr2[DFU_FRAME_WORDS];
    uint8_t pv[DP_WORDS], pn[DP_WORDS], pd[DP_WORDS], sn[DS_WORDS], sd[DS_WORDS];
};

static int16_t clamp_n(int16_t n_req)
{
    if (n_req > DF_N_HI) return DF_N_HI;
    return n_req > DF_N_LO ? n_req : DF_N_LO;
}

static int unpack(struct ws *w, struct df_masks *m, int16_t flags, int16_t n, int16_t *code)
{
    int i, rc;
    memset(&w->dm, 0, sizeof w->dm);
    memcpy(w->dm.svalid, w->sv, sizeof w->sv);
    for (i = 0; i < DP_WORDS; i++) w->dm.pvalid[i] = w->sv[DF_REC + i];
    w->dm.fvalid = w->fv;
    memcpy(w->st2, w->S, sizeof w->S);
    memcpy(w->p2, w->S + DF_REC, sizeof w->p2);
    memset(w->prev2, 0, sizeof w->prev2);
    memcpy(w->fr2, w->F, sizeof w->F);
    rc = dec_frame_unpack(w->st2, w->fr2, w->p2, w->prev2, flags, n, code, &w->dm);
    if (rc == DFU_BAD) return DF_BAD;
    if (rc == DFU_NEED) {
        for (i = 0; i < DS_WORDS; i++)
            if (w->dm.sneed[i] && !w->sv[i]) m->sneed[i] = 1;
        for (i = 0; i < DP_WORDS; i++)
            if (w->dm.pneed[i] && !w->sv[DF_REC + i]) m->sneed[DF_REC + i] = 1;
        if (w->dm.fneed && !w->fv) m->fneed = 1;
        return DF_NEED;
    }
    for (i = 0; i < DS_WORDS; i++)
        if (w->dm.sdef[i]) { w->S[i] = w->st2[i]; w->sv[i] = 1; }
    for (i = 0; i < DP_WORDS; i++)
        if (w->dm.pdef[i]) { w->S[DF_REC + i] = w->p2[i]; w->sv[DF_REC + i] = 1; }
    for (i = 0; i < DP_WORDS; i++)
        if (w->dm.prevdef[i]) { w->L[i] = w->prev2[i]; w->lv[i] = 1; }
    if (w->dm.fdef) { memcpy(w->F, w->fr2, sizeof w->F); w->fw = 1; }
    return DF_OK;
}

static int synth(struct ws *w, struct df_masks *m, int16_t *pcm, int n, int half)
{
    uint16_t *rec = half ? w->S + DF_REC : w->L;
    uint8_t *recv = half ? w->sv + DF_REC : w->lv;
    int i, rc;
    memcpy(w->p2, rec, sizeof w->p2);
    memcpy(w->pv, recv, sizeof w->pv);
    memcpy(w->st2, w->S, sizeof w->S);
    memset(w->pn, 0, sizeof w->pn);
    memset(w->sn, 0, sizeof w->sn);
    rc = dec_synthesize_frame(pcm, n, (int16_t)(half ? 1 : 0), w->p2, w->st2, w->pv, w->sv,
                              w->pn, w->sn, w->pd, w->sd);
    if (rc == DSF_BAD) return DF_BAD;
    if (rc == DSF_NEED) {
        for (i = 0; i < DS_WORDS; i++)
            if (w->sn[i] && !w->sv[i]) m->sneed[i] = 1;
        for (i = 0; i < DP_WORDS; i++)
            if (w->pn[i] && !recv[i]) {
                if (half) m->sneed[DF_REC + i] = 1;
                else m->lneed[i] = 1;
            }
        return DF_NEED;
    }
    for (i = 0; i < DS_WORDS; i++)
        if (w->sd[i]) { w->S[i] = w->st2[i]; w->sv[i] = 1; }
    for (i = 0; i < DP_WORDS; i++)
        if (w->pd[i]) { rec[i] = w->p2[i]; recv[i] = 1; }
    return DF_OK;
}

int dec_frame(int16_t pcm[DF_N_HI], int *n, int16_t n_req, int16_t flags, int16_t half,
              uint16_t st[DS_WORDS], uint16_t frame[DFU_FRAME_WORDS], uint16_t loc[DP_WORDS],
              int16_t *code, struct df_masks *m)
{
    struct ws w;
    int16_t nn = clamp_n(n_req), c = 0, y[DF_N_HI];
    int i, rc;

    memset(&w, 0, sizeof w);
    for (i = 0; i < DS_WORDS; i++) { w.sv[i] = m->svalid[i]; w.S[i] = w.sv[i] ? st[i] : 0; }
    for (i = 0; i < DP_WORDS; i++) { w.lv[i] = m->lvalid[i]; w.L[i] = w.lv[i] ? loc[i] : 0; }
    w.fv = m->fvalid;
    if (w.fv) memcpy(w.F, frame, sizeof w.F);
    memset(m->sneed, 0, sizeof m->sneed);
    memset(m->lneed, 0, sizeof m->lneed);
    m->fneed = 0;

    if (nn < DSF_MIN_N) return DF_BAD;
    w.S[DS_W_B8] = DF_B8_VAL;
    w.sv[DS_W_B8] = 1;

    if (half == 0) {
        rc = unpack(&w, m, flags, nn, &c);
        if (rc != DF_OK) return rc;
    }
    rc = synth(&w, m, y, nn, half != 0);
    if (rc != DF_OK) return rc;

    for (i = 0; i < nn; i++) pcm[i] = y[i];
    *n = nn;
    memcpy(st, w.S, sizeof w.S);
    memcpy(m->sdef, w.sv, sizeof w.sv);
    memcpy(loc, w.L, sizeof w.L);
    memcpy(m->ldef, w.lv, sizeof w.lv);
    if (w.fw) memcpy(frame, w.F, sizeof w.F);
    m->fdef = w.fw;
    *code = c;
    return DF_OK;
}
