/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "pitch_track.h"
#include "pitch_peak_search_iter.h"

#define PT_LIMIT      32
#define PT_LVL_HIGH   9216
#define PT_LVL_MID    8192
#define PT_F0_MIN     3277
#define PT_F0_MAX     31744
#define PT_CONF_HI    13107
#define PT_CONF_LO    6554

static int16_t search_mode(const int16_t *h, const int16_t *t)
{
    int16_t lvl = t[TRK_SMOOTH], prev = h[PT_PITCH_HIST];
    if (t[TRK_COUNT] < 3) return 4;
    if (lvl >= PT_LVL_HIGH && prev >= PT_LVL_HIGH) return 6;
    if (lvl < PT_LVL_MID) return 4;
    return prev >= PT_LVL_MID ? 5 : 4;
}

static void hand_on(int16_t *h)
{
    int16_t cur = h[PT_CONF], prev = h[PT_CONF_HIST];
    int use_prev = 0, use_cur = 0;
    if (cur >= PT_CONF_HI + 1 && prev < PT_CONF_HI) {
        use_prev = 1;
    } else if (prev >= PT_CONF_HI + 1 && cur < PT_CONF_HI) {
        use_cur = 1;
    } else if (prev > PT_CONF_LO && cur < (int16_t)(prev >> 1)) {
        use_cur = 1;
    }
    if (use_prev) {
        h[PT_PITCH_OUT] = h[PT_PITCH_HIST];
        h[PT_CONF_OUT] = h[PT_CONF_HIST];
    } else if (use_cur) {
        h[PT_PITCH_OUT] = h[PT_PITCH];
        h[PT_CONF_OUT] = h[PT_CONF];
    } else {
        h[PT_PITCH_OUT] = (int16_t)(((int32_t)h[PT_PITCH] + h[PT_PITCH_HIST]) >> 1);
        h[PT_CONF_OUT] = (int16_t)(((int32_t)h[PT_CONF] + h[PT_CONF_HIST]) >> 1);
    }
}

int pitch_track(int16_t h[PT_WORDS], int16_t trk[TRK_WORDS], int16_t flag, struct pitch_track_in *in,
                int16_t *pitch)
{
    int16_t H[PT_WORDS], T[TRK_WORDS], xw[PCC_WIN], f0, out, ret;
    struct pcc_args a;
    int i, rc;

    for (i = 0; i < PT_WORDS; i++) H[i] = h[i];
    for (i = 0; i < TRK_WORDS; i++) T[i] = trk[i];
    for (i = 2; i >= 0; i--) {
        H[PT_PITCH_HIST + i] = H[PT_PITCH + i];
        H[PT_CONF_HIST + i] = H[PT_CONF + i];
    }
    if (flag == 0) T[TRK_COUNT] = 0;

    rc = pitch_peak_search_iter_bounded(in->x, in->xvalid, in->xlo, in->xhi, search_mode(H, T), PT_LIMIT, &f0,
                                        &in->miss_lo, &in->miss_hi);
    if (rc == PITCH_SEARCH_MISS) return PT_NEED_RANGE;
    if (rc != PITCH_SEARCH_OK) return PT_BAD;

    a.p = f0 > PT_F0_MAX ? PT_F0_MAX : f0 < PT_F0_MIN ? PT_F0_MIN : f0;
    a.prev = T[TRK_GAIN];
    a.ratio = T[TRK_HOLD];
    a.count = T[TRK_COUNT];
    a.stk[PCC_REF1] = T[TRK_SMOOTH];
    a.stk[PCC_REF2] = T[TRK_COUNT] <= 0 ? T[TRK_SMOOTH] : H[PT_PITCH_HIST];
    a.stk[PCC_REF3] = H[PT_PITCH_HIST];
    a.stk[PCC_SCORE] = H[PT_CONF_HIST];
    a.stk[PCC_FLAG] = flag;
    for (i = 0; i < PCC_WIN; i++) xw[i] = in->x[i];
    rc = pitch_candidate_check(xw, in->spec, &a, in->xu, in->su, in->wu, &out, &ret);
    if (rc == PCC_NEED) return PT_NEED_MARKS;
    if (rc != 0) return PT_BAD;

    H[PT_CONF] = out;
    H[PT_PITCH] = ret;
    enc_level_tracker(T, ret, H[PT_PITCH_HIST], out, H[PT_CONF_HIST]);
    hand_on(H);

    for (i = 0; i < PT_WORDS; i++) h[i] = H[i];
    for (i = 0; i < TRK_WORDS; i++) trk[i] = T[i];
    *pitch = H[PT_PITCH];
    return PT_OK;
}
