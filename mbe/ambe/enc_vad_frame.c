/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_vad_frame.h"
#include "enc_vad_energy_db.h"
#include "fix_pow2_q.h"
#include "enc_vad_noise_level_update.h"
#include "enc_vad_decide.h"
#include "fix_add_float.h"

static int16_t hi16(int64_t v) { return (int16_t)(uint16_t)(((uint64_t)v >> 16) & 0xFFFFu); }

static int exp32(int32_t v)
{
    uint32_t u = (uint32_t)v, s = u >> 31;
    int n = 0, b;
    if (v == 0) return 0;
    for (b = 30; b >= 0 && ((u >> b) & 1u) == s; b--) n++;
    return n;
}

static int16_t shift_hi(int16_t m, int16_t count)
{
    int n = count > 31 ? 31 : count < -32 ? -32 : count;
    int64_t v = (int64_t)m * 65536;
    if (n >= 0) return hi16((int64_t)((uint64_t)v << n));
    return hi16(v >> -n);
}

static int16_t band_gain(int16_t noise)
{
    int16_t x, p;
    if (noise >= -5120) return 17818;
    x = hi16((int64_t)(noise + 5120) * 21770);
    if (x < -850) x = -850;
    p = fix_pow2_q(x, 7, 0);
    return hi16((int64_t)p * 35636);
}

static void shift_histories(int16_t *r)
{
    int i, k;
    for (i = VAD_METRIC_HIST - 1; i > 0; i--)
        r[VAD_REC_METRIC + i] = r[VAD_REC_METRIC + i - 1];
    for (k = VAD_PAIR_HIST - 1; k > 0; k--) {
        for (i = 0; i < VAD_PAIR_WORDS; i++)
            r[VAD_REC_PAIR + k * VAD_PAIR_WORDS + i] = r[VAD_REC_PAIR + (k - 1) * VAD_PAIR_WORDS + i];
        r[VAD_REC_DIFF0 + k] = r[VAD_REC_DIFF0 + k - 1];
    }
}

static void to_band_state(struct vad_band_update *b, const int16_t *r)
{
    int i;
    for (i = 0; i < VAD_NBANDS; i++) {
        b->prev[i] = (int32_t)(((uint32_t)(uint16_t)r[VAD_REC_PREV + 2 * i] << 16)
                               | (uint16_t)r[VAD_REC_PREV + 2 * i + 1]);
        b->lvl_m[i] = r[VAD_REC_LVL_M + i];
        b->lvl_e[i] = r[VAD_REC_LVL_E + i];
        b->trk_m[i] = r[VAD_REC_TRK_M + i];
        b->trk_e[i] = r[VAD_REC_TRK_E + i];
        b->cnt[i] = r[VAD_REC_CNT + i];
    }
    for (i = 0; i < VAD_PAIR_WORDS; i++) b->pair_m[i] = r[VAD_REC_PAIR + i];
    b->prev_e = r[VAD_REC_PREV_E];
    b->diff0 = r[VAD_REC_DIFF0];
    b->score = r[VAD_REC_SCORE];
    b->peak = 0;
    b->avg = r[VAD_REC_AVG];
}

static void from_band_state(int16_t *r, const struct vad_band_update *b)
{
    int i;
    for (i = 0; i < VAD_NBANDS; i++) {
        r[VAD_REC_PREV + 2 * i] = (int16_t)(uint16_t)((uint32_t)b->prev[i] >> 16);
        r[VAD_REC_PREV + 2 * i + 1] = (int16_t)(uint16_t)(uint32_t)b->prev[i];
        r[VAD_REC_LVL_M + i] = b->lvl_m[i];
        r[VAD_REC_LVL_E + i] = b->lvl_e[i];
        r[VAD_REC_TRK_M + i] = b->trk_m[i];
        r[VAD_REC_TRK_E + i] = b->trk_e[i];
        r[VAD_REC_CNT + i] = b->cnt[i];
    }
    for (i = 0; i < VAD_PAIR_WORDS; i++) r[VAD_REC_PAIR + i] = b->pair_m[i];
    r[VAD_REC_PREV_E] = b->prev_e;
    r[VAD_REC_DIFF0] = b->diff0;
    r[VAD_REC_SCORE] = b->score;
    r[VAD_REC_AVG] = b->avg;
}

static int16_t adapt_decay(int16_t adapt, int16_t level)
{
    int32_t a = (int32_t)adapt * 58982, l = (int32_t)level * 52428;
    int ea = exp32(a), el = exp32(l);
    int16_t ma = hi16((int64_t)((uint64_t)(int64_t)a << ea)), ml = hi16((int64_t)((uint64_t)(int64_t)l << el));
    int16_t e, m;
    m = fix_add_float(ml, (int16_t)(4 - el), ma, (int16_t)(7 - ea), &e);
    return shift_hi(m, (int16_t)(uint16_t)((uint16_t)e - 7u));
}

int enc_vad_frame(int16_t rec[VAD_REC_WORDS], const int32_t cur[VAD_NBANDS], int16_t cur_e,
                  int16_t t1, int16_t *hist, uint16_t *cnt_read)
{
    struct vad_band_update b;
    int16_t noise, gain, ret, metric, decision;

    shift_histories(rec);

    rec[VAD_REC_LEVEL] = enc_vad_energy_db(cur, cur_e, t1);
    noise = rec[VAD_REC_NOISE];
    gain = band_gain(noise);

    to_band_state(&b, rec);
    if (enc_vad_band_update(&b, cur, cur_e, t1, rec[VAD_REC_FRAMES], gain, noise, &ret, cnt_read))
        return 1;
    from_band_state(rec, &b);

    rec[VAD_REC_NOISE] = enc_vad_noise_level_update(noise, rec[VAD_REC_LEVEL], ret);
    metric = ret < b.peak ? b.peak : ret;
    decision = enc_vad_decide(&metric, rec[VAD_REC_REF], rec[VAD_REC_LEVEL], rec[VAD_REC_NOISE],
                              rec[VAD_REC_ADAPT], rec[VAD_REC_HIST], rec[VAD_REC_FRAMES]);
    rec[VAD_REC_METRIC] = metric;

    if (decision == 0)
        rec[VAD_REC_ADAPT] = adapt_decay(rec[VAD_REC_ADAPT], rec[VAD_REC_LEVEL]);
    if (rec[VAD_REC_FRAMES] < VAD_FRAMES_MAX)
        rec[VAD_REC_FRAMES] = (int16_t)(rec[VAD_REC_FRAMES] + 1);
    rec[VAD_REC_HIST] = (int16_t)(uint16_t)(((uint16_t)rec[VAD_REC_HIST] << 1) | (uint16_t)decision);
    *hist = rec[VAD_REC_HIST];
    return 0;
}
