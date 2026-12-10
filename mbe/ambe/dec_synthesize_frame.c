/* SPDX-License-Identifier: GPL-3.0-or-later */

#include <string.h>
#include "dec_synthesize_frame.h"
#include "util_fill16.h"
#include "dec_phase_regen.h"
#include "spec_log2_to_linear.h"
#include "dec_spectral_enhance.h"
#include "dec_vuv_carry_amp_limit.h"
#include "dec_params_copy.h"
#include "dec_vuv_by_frame_type.h"
#include "util_tone_id_class.h"
#include "dec_voiced_level_smooth.h"
#include "spec_lf_rolloff_quadratic.h"
#include "dec_spec_hf_scale.h"
#include "dec_unvoiced_synth.h"
#include "dec_voiced_synth.h"
#include "dec_amp_envelope_table.h"
#include "dec_voiced_harmonic_synth.h"
#include "dec_voiced_osc_bank.h"
#include "util_hpf_iir32.h"
#include "fix_round_shl_array.h"

struct ws {
    uint16_t P[DP_WORDS], S[DS_WORDS];
    uint8_t pd[DP_WORDS], sd[DS_WORDS];
    uint8_t *pneed, *sneed;
    int miss;
};

static void reqp(struct ws *w, int i, int k)
{
    for (; k > 0; k--, i++)
        if (!w->pd[i]) { w->pneed[i] = 1; w->miss = 1; }
}

static void reqs(struct ws *w, int i, int k)
{
    for (; k > 0; k--, i++)
        if (!w->sd[i]) { w->sneed[i] = 1; w->miss = 1; }
}

static void defp(struct ws *w, int i, int k) { memset(&w->pd[i], 1, (size_t)k); }
static void defs(struct ws *w, int i, int k) { memset(&w->sd[i], 1, (size_t)k); }

static int vuv_flags_reads(struct ws *w, const uint16_t *r, int base_is_s, int base)
{
    int16_t mode;
    void (*req)(struct ws *, int, int) = base_is_s ? reqs : reqp;
    req(w, base + DP_MODE, 1);
    if (w->miss) return 0;
    mode = (int16_t)r[DP_MODE];
    if (mode == 1) {
        req(w, base + DP_VUV, 2);
        req(w, base + DP_F0, 1);
        req(w, base + DP_L, 1);
    } else if (mode == 3) {
        int cls;
        req(w, base + DP_W1, 1);
        if (w->miss) return 0;
        cls = util_tone_id_class((int16_t)r[DP_W1]);
        if (cls >= 1 && cls <= 3) req(w, base + DP_VUV, 1);
        if (cls <= 3) req(w, base + DP_VUV + 1, 1);
    }
    return !w->miss;
}

static int voiced_reads(struct ws *w, int n, const int16_t *cls, int16_t level)
{
    struct dec_vs_plan pl;
    uint16_t *vs = &w->S[DSF_VS], *cur = w->P, *prev = &w->S[DSF_PREV];
    int end, lo1, hi1, hi2, ncls, i, j, k, placed = 0;
    uint8_t need[257];
    reqs(w, DSF_PREV + DP_VUV, 3);
    reqp(w, DP_VUV, 3);
    reqp(w, DP_L, 1);
    reqp(w, DP_W42, 1);
    reqs(w, DSF_VS + DVS_HIST, DVS_HIST_N);
    reqs(w, DSF_VS + DVS_PHASE, DVS_POS_E - DVS_PHASE + 1);
    if (w->miss) return 0;
    if (!dec_voiced_synth_plan(&pl, vs, cur, prev, n, level)) return -1;
    end = (int16_t)cur[DP_L];
    lo1 = pl.start;
    hi1 = pl.start < end ? end : pl.start;
    hi2 = pl.vcur && end > 0 ? end : 0;
    if ((lo1 < hi1 && (lo1 < 0 || end > DP_NAMP)) || hi2 > DP_NAMP) return -1;
    ncls = hi1 > hi2 ? hi1 : hi2;
    for (i = 0; i < ncls; i++) {
        int in1 = i >= lo1 && i < hi1, in2 = i < hi2;
        if (!in1 && !in2) continue;
        reqp(w, DP_AMP + i, 1);
        if ((in1 && cls[i] == 2) || (in2 && cls[i] == 1)) reqs(w, DSF_VS + DVS_HPHASE + i, 1);
        if (in1 && cls[i] == 2) placed++;
    }
    if (placed > 0) reqp(w, DP_W7, 1);
    if (pl.vprev && pl.count > 0) {
        int16_t mant[DEC_OSC_BANK_MAX], expo[DEC_OSC_BANK_MAX];
        struct dec_vh_plan h;
        uint32_t kh;
        reqs(w, DSF_VS + DVS_BLK_EXP, 1);
        if (w->miss) return 0;
        if (pl.count > DEC_OSC_BANK_MAX
            || dec_amp_envelope_table(pl.phase0, pl.sel, pl.diff, (int16_t)n, pl.count, mant, expo) != 0)
            return -1;
        memset(need, 0, sizeof need);
        for (k = 0; k < pl.count; k++) {
            int m;
            if (!dec_voiced_harmonic_plan(&h, mant[k], expo[k], (int16_t)prev[DP_F0], (int16_t)vs[DVS_BLK_EXP]))
                return -1;
            m = h.n_in + h.n_flat + h.n_out;
            for (kh = (uint32_t)h.phase, j = 0; j < m; j++) {
                i = (int)((kh >> 16) & 0xFFu);
                need[i] = need[i + 1] = 1;
                kh += (uint32_t)((int32_t)h.inc * 32);
            }
        }
        for (i = 0; i < 257; i++)
            if (need[i]) reqs(w, DSF_VS + DVS_TAB + i, 1);
    }
    return !w->miss;
}

static int run(struct ws *w, int16_t *pcm, int n, int16_t repeat)
{
    uint16_t *P = w->P, *S = w->S, *Q = &w->S[DSF_PREV];
    int16_t fp[DEC_VUV_HARM], fq[DEC_VUV_HARM], mode, L;
    int32_t out[DSF_MAX_N + 1], hpf[HPF_NSTATE];
    int i, r, vw;

    if (n < DSF_MIN_N || n > DSF_MAX_N) return DSF_BAD;

    reqs(w, DSF_FLAGS, 1);
    if (w->miss) return DSF_NEED;
    if (!(S[DSF_FLAGS] & 1)) {
        reqp(w, DP_MODE, 1);
        reqp(w, DP_L, 1);
        if (w->miss) return DSF_NEED;
        mode = (int16_t)P[DP_MODE];
        L = (int16_t)P[DP_L];
        if (L < 1 || L > SPEC_L2L_N) return DSF_BAD;
        reqp(w, DP_AMP, L);
        if (w->miss) return DSF_NEED;
        if (mode != 1) {
            util_fill16(&S[DSF_PHASE], 0, DS_ZERO_B_N);
        } else {
            dec_phase_regen((int16_t *)&S[DSF_PHASE], (const int16_t *)&P[DP_AMP], L);
        }
        defs(w, DSF_PHASE, DS_ZERO_B_N);
        {
            int16_t e;
            spec_log2_to_linear((int16_t *)&P[DP_AMP], L, &e);
            P[DP_W42] = (uint16_t)e;
            defp(w, DP_AMP, DP_NAMP);
            defp(w, DP_W42, 1);
        }
        if (mode == 1) {
            int16_t amp[DSE_MAX_L], ex = (int16_t)P[DP_W42], lm, le, level, lexp, thr;
            reqp(w, DP_F0, 1);
            reqs(w, DSF_ENH_M, 2);
            if (w->miss) return DSF_NEED;
            lm = (int16_t)S[DSF_ENH_M];
            le = (int16_t)S[DSF_ENH_E];
            for (i = 0; i < L; i++) amp[i] = (int16_t)P[DP_AMP + i];
            r = dec_spectral_enhance(amp, L, &ex, (int16_t)P[DP_F0], &lm, &le);
            if (r < 0) return DSF_BAD;
            S[DSF_ENH_M] = (uint16_t)lm;
            S[DSF_ENH_E] = (uint16_t)le;
            if (r > 0) {
                for (i = 0; i < L; i++) P[DP_AMP + i] = (uint16_t)amp[i];
                P[DP_W42] = (uint16_t)ex;
            }

            level = (int16_t)S[DSF_ENH_M];
            lexp = (int16_t)S[DSF_ENH_E];
            if (level != 0) {
                const int16_t *h = (const int16_t *)&S[DSF_PITCH_HIST];
                reqs(w, DSF_PITCH_HIST + VC_H_CUR, 2);
                if (w->miss) return DSF_NEED;
                if (dec_vuv_carry_reads_hab(h[VC_H_CUR], h[VC_H_PREV])) {
                    reqs(w, DSF_PITCH_HIST + VC_H_A, 1);
                    reqs(w, DSF_PITCH_HIST + VC_H_B, 1);
                    if (w->miss) return DSF_NEED;
                }
                if (dec_vuv_carry_threshold(level, lexp, h, &thr)) {
                    int16_t pt[DP_WORDS];
                    reqs(w, DSF_PREV + VC_L, 1);
                    reqs(w, DSF_PREV + VC_STEP, 1);
                    if (w->miss) return DSF_NEED;
                    memcpy(pt, P, sizeof pt);
                    if (dec_vuv_carry_fill(pt, (const int16_t *)Q, thr) & 1) {
                        reqs(w, DSF_PREV + VC_MASK, 2);
                        if (w->miss) return DSF_NEED;
                        memcpy(pt, P, sizeof pt);
                        if (dec_vuv_carry_fill(pt, (const int16_t *)Q, thr) & 2) {
                            reqp(w, VC_MASK, 2);
                            if (w->miss) return DSF_NEED;
                        }
                    }
                }
            }
            dec_vuv_carry_amp_limit((int16_t *)P, (const int16_t *)Q, (const int16_t *)&S[DSF_PITCH_HIST],
                                            level, lexp);
        }
        if (mode == 2) {
            for (i = 0; i < DP_WORDS; i++)
                if (i != DP_W3 && i != DP_PTR && i != DP_PTR + 1) reqp(w, i, 1);
            if (w->miss) return DSF_NEED;
            dec_params_copy(&S[DSF_SAVED], P);
            for (i = 0; i < DP_WORDS; i++)
                if (i != DP_W3) w->sd[DSF_SAVED + i] = 1;
        }
    }

    P[DP_PTR] = P[DP_PTR + 1] = 0;
    defp(w, DP_PTR, 2);
    if (!vuv_flags_reads(w, P, 0, 0)) return DSF_NEED;
    mode = (int16_t)P[DP_MODE];
    if (mode < 1 || mode > 3) return DSF_BAD;
    if (mode == 1 && ((int16_t)P[DP_L] < 1 || (int16_t)P[DP_L] > DEC_VUV_HARM)) return DSF_BAD;
    if (dec_vuv_by_frame_type(fp, P, &vw) < 0) return DSF_BAD;
    if (vw) defp(w, DP_VUV, 2);
    Q[DP_PTR] = Q[DP_PTR + 1] = 0;
    defs(w, DSF_PREV + DP_PTR, 2);
    if (!vuv_flags_reads(w, Q, 1, DSF_PREV)) return DSF_NEED;
    if ((int16_t)Q[DP_MODE] == 1 && (int16_t)Q[DP_L] > DEC_VUV_HARM) return DSF_BAD;
    if (dec_vuv_by_frame_type(fq, Q, &vw) < 0) return DSF_BAD;
    if (vw) defs(w, DSF_PREV + DP_VUV, 2);

    if (mode != 3) {
        int cnt;
        if (repeat == 0) {
            reqp(w, DP_VUV, 3);
            reqs(w, DSF_LEVEL, 1);
            if (w->miss) return DSF_NEED;
            S[DSF_LEVEL] = (uint16_t)dec_voiced_level_smooth(((uint32_t)P[DP_VUV] << 16) | P[DP_VUV + 1],
                                                             (int16_t)S[DSF_LEVEL], (int16_t)P[DP_F0]);
        }
        reqp(w, DP_F0, 1);
        reqs(w, DSF_LEVEL, 1);
        if (w->miss) return DSF_NEED;
        cnt = spec_lf_rolloff_count((int16_t)P[DP_F0], (int16_t)S[DSF_LEVEL]);
        if (cnt < 0 || cnt > DP_NAMP) return DSF_BAD;
        reqp(w, DP_AMP, cnt);
        if (w->miss) return DSF_NEED;
        spec_lf_rolloff_quadratic((int16_t *)&P[DP_AMP], (int16_t)P[DP_F0], (int16_t)S[DSF_LEVEL]);
        reqp(w, DP_L, 1);
        if (w->miss) return DSF_NEED;
        L = (int16_t)P[DP_L];
        if (L < 1 || L > DP_NAMP) return DSF_BAD;
        reqp(w, DP_W42, 1);
        reqp(w, DP_AMP, L);
        if (w->miss) return DSF_NEED;
        if (dec_spec_hf_scale(P)) return DSF_BAD;
    }

    memset(out, 0, sizeof out);
    reqs(w, DSF_LEVEL, 1);
    if (mode != 3) {
        L = (int16_t)P[DP_L];
        if (L < 1 || L > DUS_MAX_L) return DSF_BAD;
        reqp(w, DP_F0, 1);
        reqp(w, DP_W42, 1);
        reqp(w, DP_AMP, L);
        reqs(w, DSF_UV, DS_NOISE_N + 1);
    }
    reqs(w, DS_ZERO_D, n);
    reqs(w, DS_W_3BB, 1);
    if (w->miss) return DSF_NEED;
    if (dec_unvoiced_synth(out, n, &S[DSF_UV], P, fp, (int16_t)S[DSF_LEVEL])) return DSF_BAD;
    defs(w, mode == 3 ? DSF_UV + 1 : DSF_UV, mode == 3 ? DUS_UV_WORDS - 1 : DUS_UV_WORDS);

    r = voiced_reads(w, n, fp, (int16_t)S[DSF_LEVEL]);
    if (r < 0) return DSF_BAD;
    if (r == 0) return DSF_NEED;
    if (!dec_voiced_synth(out, n, &S[DSF_VS], P, Q, fp, (int16_t)S[DSF_LEVEL])) return DSF_BAD;
    defs(w, DSF_VS, DVS_POS_E + 1);
    defs(w, DSF_VS + DVS_BLK_EXP, DVS_WORDS - DVS_BLK_EXP);

    reqs(w, DSF_HPF, 2 * HPF_NSTATE);
    if (w->miss) return DSF_NEED;
    for (i = 0; i < HPF_NSTATE; i++)
        hpf[i] = (int32_t)(((uint32_t)S[DSF_HPF + 2 * i] << 16) | S[DSF_HPF + 2 * i + 1]);
    util_hpf_iir32(out, out, hpf, n);
    for (i = 0; i < HPF_NSTATE; i++) {
        S[DSF_HPF + 2 * i] = (uint16_t)((uint32_t)hpf[i] >> 16);
        S[DSF_HPF + 2 * i + 1] = (uint16_t)hpf[i];
    }
    fix_round_shl_array(pcm, out, n, DSF_SHIFT);

    for (i = 0; i < DP_WORDS; i++)
        if (i != DP_W3 && i != DP_PTR && i != DP_PTR + 1) reqp(w, i, 1);
    if (w->miss) return DSF_NEED;
    P[DP_PTR] = P[DP_PTR + 1] = 0;
    dec_params_copy(Q, P);
    for (i = 0; i < DP_WORDS; i++)
        if (i != DP_W3) w->sd[DSF_PREV + i] = 1;
    (void)fq;
    return DSF_OK;
}

int dec_synthesize_frame(int16_t *pcm, int n, int16_t repeat, uint16_t p[DP_WORDS], uint16_t st[DS_WORDS],
                         const uint8_t pvalid[DP_WORDS], const uint8_t svalid[DS_WORDS],
                         uint8_t pneed[DP_WORDS], uint8_t sneed[DS_WORDS],
                         uint8_t pdef[DP_WORDS], uint8_t sdef[DS_WORDS])
{
    struct ws w;
    int16_t y[DSF_MAX_N];
    int i, rc;
    for (i = 0; i < DP_WORDS; i++) {
        w.P[i] = pvalid[i] ? p[i] : 0;
        w.pd[i] = pvalid[i];
    }
    for (i = 0; i < DS_WORDS; i++) {
        w.S[i] = svalid[i] ? st[i] : 0;
        w.sd[i] = svalid[i];
    }
    w.pneed = pneed;
    w.sneed = sneed;
    w.miss = 0;
    rc = run(&w, y, n, repeat);
    if (rc != DSF_OK) return rc;
    for (i = 0; i < n; i++) pcm[i] = y[i];
    for (i = 0; i < DP_WORDS; i++) {
        p[i] = w.P[i];
        pdef[i] = w.pd[i];
    }
    for (i = 0; i < DS_WORDS; i++) {
        st[i] = w.S[i];
        sdef[i] = w.sd[i];
    }
    return DSF_OK;
}
