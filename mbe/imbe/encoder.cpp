// SPDX-License-Identifier: GPL-3.0-or-later

#include "constants.h"
#include "core.h"
#include "encoder_state.h"
#include "native_tables.h"
#include "spectrum_tables.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <new>

namespace imbe::detail {
// IMBE pitch analysis, voicing decisions and frame quantization.

// Truncate with saturation and map NaN to zero.
static inline int32_t f2i_sat(float x) {
    if (x != x)
        return 0;
    if (x >= 2147483648.0f)
        return INT32_MAX;
    if (x < -2147483648.0f)
        return INT32_MIN;
    return (int32_t)x;
}

// Exact inherited IMBE parameter defaults.
void encoder_knobs_default(EncoderParameters *storage) {
    *storage = {
        0x1.0000000000000p+0f,   // layout
        0x1.0da4820000000p+7f,   // hp_fc
        0x1.0000000000000p+0f,   // hp_comp
        -0x1.e000000000000p+7f,  // offset
        -0x1.e200000000000p+7f,  // amp_off
        0x1.3ab3cc0000000p-1f,   // yin_w
        0x1.a0d09e0000000p-3f,   // low_pen
        0x1.cccccc0000000p-1f,   // jump
        0x1.99999a0000000p-4f,   // jump_free
        0x1.5c28f60000000p-1f,   // vthr
        0x0.0p+0f,               // vslope
        0x1.9696600000000p-3f,   // bw_exp
        -0x1.17fe1a0000000p+6f,  // sil_abs
        0x1.8bf50e0000000p+2f,   // sil_rel
        0x1.47ae140000000p-6f,   // floor_up
        0x1.0000000000000p+3f,   // hang
        0x1.eb33340000000p+3f,   // voff
        0x1.e471e40000000p+3f,   // uoff
        -0x1.3333340000000p-2f,  // gain_bias
        0x1.155bb20000000p-1f,   // wexp
        0x1.0000000000000p+3f,   // beam
        0x1.0000000000000p+4f,   // silent_b1
        0x1.0000000000000p-1f,   // vblend
        {-0x1.0000000000000p-2f, // vt0
         -0x1.eb851e0000000p-6f, // vt1
         0x0.0p+0f,              // vt2
         0x0.0p+0f,              // vt3
         0x0.0p+0f,              // vt4
         0x0.0p+0f,              // vt5
         0x0.0p+0f,              // vt6
         0x0.0p+0f,              // vt7
         0x0.0p+0f},             // vt8
        {-0x1.cadc740000000p-3f, // ut0
         -0x1.4f13ce0000000p-5f, // ut1
         -0x1.41b1960000000p-3f, // ut2
         0x0.0p+0f,              // ut3
         -0x1.3e425a0000000p-6f, // ut4
         0x1.a7c7c60000000p-3f,  // ut5
         0x0.0p+0f,              // ut6
         0x0.0p+0f,              // ut7
         0x0.0p+0f},             // ut8
        0x1.77c7c60000000p-1f,   // sil_off
        0x1.99999a0000000p-5f,   // sm_prev
        0x0.0p+0f,               // sm_next
        0x1.0000000000000p+0f,   // sm_clamp
        0x1.dbcdc20000000p-2f,   // gl_w
        0x0.0p+0f,               // u_f0s
        0x1.dc00000000000p+6f,   // uv_b0
        0x1.0000000000000p+0f,   // sil_uv
        0x1.e666660000000p-1f,   // pk_thr
        0x1.3333340000000p-3f,   // pk_red
        0x0.0p+0f,               // uv_guard
        -0x1.8000000000000p+1f,  // q_off
        0x0.0p+0f,               // v_hyst
        0x0.0p+0f,               // on_uv
        0x0.0p+0f,               // on_off
        0x1.0000000000000p+0f,   // vtab
        0x1.99999a0000000p-5f,   // vtab_off
        -0x1.e000000000000p+3f,  // bl_thr
        0x1.3333340000000p-1f,   // bl_scale
        0x1.0000000000000p+0f,   // bl_v0
        0x1.0000000000000p+0f,   // oct_pen
        0x0.0p+0f,               // sub_tol
        0x1.0000000000000p+0f,   // sub_on
        0x0.0p+0f,               // sub_la
        0x0.0p+0f,               // on_db
        0x1.0000000000000p+0f,   // on_lp
        0x1.99999a0000000p-4f,   // pn_w
        0x0.0p+0f,               // v_str
        0x1.3333340000000p-2f,   // v_e0
        0x1.e000000000000p+6f,   // v_b0
        0x0.0p+0f,               // whf
        0x0.0p+0f,               // rs_enh
        0x0.0p+0f,               // rs_eoff
        0x1.0000000000000p+0f,   // rs_k
        0x1.0000000000000p+0f,   // rs_gspan
        0x0.0p+0f,               // rs_src
        0x1.4bbf900000000p+3f,   // rs_floor
        0x0.0p+0f,               // rs_wexp
        0x1.0000000000000p+0f,   // rs_asym
        0x0.0p+0f,               // rs_mix
        0x0.0p+0f,               // rs_gw
        0x1.6666660000000p-2f,   // iv_lo
        -0x1.99999a0000000p-4f,  // iv_hi
        0x1.0000000000000p+0f,   // iv_q0
        0x0.0p+0f,               // v_hsym
        0x0.0p+0f,               // hpc_lo
        0x0.0p+0f,               // v_br
        0x1.4000000000000p+3f,   // v_br_db
        0x0.0p+0f,               // v_isl
        0x1.8000000000000p+2f,   // v_isl_db
        0x0.0p+0f,               // v_on
        0x1.4000000000000p+4f,   // v_on_db
        0x0.0p+0f,               // uv_lc
        0x1.4000000000000p+4f,   // uv_lc_db
        0x0.0p+0f,               // lc_q_db
        -0x1.0000000000000p+0f,  // uv_b0s
        0x0.0p+0f,               // v_lo
        0x1.e000000000000p+3f,   // v_lo_db
    };
}

/* ---------------------------------------------------------------- object */

void encoder_reset(EncoderState *e) {
    if (!e)
        return;
    std::memset(e->pcm_history, 0, sizeof e->pcm_history);
    std::memset(e->analysis_history, 0, sizeof e->analysis_history);
    std::memset(e->network_history, 0, sizeof e->network_history);
    e->frame_count = 0;
    viterbi_reset(&e->pitch_tracker, 120, 2);
    e->noise_floor = 0.0f;
    e->gate_hang = 0; /* floor and hang */
    reset_predictor(&e->spectrum_quantizer.predictor);
    e->input_filter = {};
    e->input_filter.cutoff = -1.0f;

    e->parameters_dirty = 1;
}

EncoderState *create_encoder() {
    auto *e = new (std::nothrow) EncoderState{};
    if (!e)
        return nullptr;
    encoder_knobs_default(&e->parameters);
    const float *f0tab = tables::pitch_frequencies;
    const float *nhtab = tables::pitch_harmonic_counts;
    for (int i = 0; i < 120; i++) {
        float f0 = f0tab[i];
        e->pitch_frequency[i] = f0;
        e->harmonic_counts[i] = f2i_sat(nhtab[i]);
        e->inverse_pitch_frequency[i] = 1.0f / f0;
        e->log_pitch_frequency[i] = log2f(f0);
    }
    for (int i = 0; i < 120; i++)
        e->relative_log_pitch[i] = e->log_pitch_frequency[0] - e->log_pitch_frequency[i];
    for (int i = 0; i < 120; i++) {
        int best = 0;
        {
            float m = constants::kSearchInfinity;
            for (int k = 0; k < 208; k++) {
                float d = log2f(fundamental_frequency(k)) - e->log_pitch_frequency[i];
                d = d < 0.0f ? -d : d;
                if (d < m) {
                    best = k;
                    m = d;
                }
            }
        }
        e->imbe_pitch_codes[i] = best;
    }
    hwin_init(&e->analysis_256, tables::analysis_window_256, 256, e->pitch_frequency,
              e->harmonic_counts, 120);
    hwin_init(&e->analysis_160, tables::analysis_window_160, 160, e->pitch_frequency,
              e->harmonic_counts, 120);
    encoder_reset(e);
    return e;
}

void destroy_encoder(EncoderState *e) { delete e; }

/* noise floor: rises by floor_up of the excess plus 0.05 dB a frame, follows the level down; the
 * gate opens when the level is above sil_abs and sil_rel above the floor, and stays open for `hang`
 * frames. Returns 1 when closed. */
int speech_gate(EncoderState *e, float level) {
    float floor = e->noise_floor;
    float up = level - floor;
    up = up < 0.0f ? 0.0f : up;
    floor = floor + e->parameters.floor_up * up;
    floor = floor + constants::kNoiseFloorRise;
    floor = level < floor ? level : floor;
    e->noise_floor = floor;
    if (level > e->parameters.sil_abs && level > floor + e->parameters.sil_rel) {
        e->gate_hang = f2i_sat(e->parameters.hang);
        return 0;
    }
    int h = e->gate_hang;
    if (h < 1)
        return 1;
    e->gate_hang = h - 1;
    return 0;
}

/* per-harmonic thresholds: from the vt/ut tables by frequency (flags[k]: voiced table), plus a log2
 * f0 term and a high-pass compensation */
void harmonic_thresholds(const EncoderState *e, const HarmonicFit *a, const uint8_t *flags, int n,
                         float *out, float f0) {
    if (n < 1)
        return;
    float f32 = f0 * 32.0f;
    const auto &fit = *a;
    const float *p = fit.log_energy;
    const float *vt = e->parameters.vt;
    const float *ut = e->parameters.ut;
    float eps = constants::kSmallEpsilon;
    for (unsigned k = 1; k <= (unsigned)n; k++) {
        float hz = (f0 * (float)k) * 8000.0f;
        uint8_t fl = *flags++;
        float t = hz * constants::kFrequencyTo500HzBands;
        float v, s;
        if (fl) {
            if (t <= 0.0f)
                v = vt[0];
            else if (t >= 8.0f)
                v = e->parameters.vt[8];
            else {
                int i = f2i_sat(t);
                float fr = t - (float)f2i_sat(t);
                float a0 = vt[i], a1 = vt[i + 1];
                v = a0 + fr * (a1 - a0);
            }
            float q = fit.log_amplitudes[k - 1];
            float r = q + e->parameters.vblend * (p[0] - q);
            s = (e->parameters.voff + r) + v;
        } else {
            if (t <= 0.0f)
                v = ut[0];
            else if (t >= 8.0f)
                v = e->parameters.ut[8];
            else {
                int i = f2i_sat(t);
                float fr = t - (float)f2i_sat(t);
                float a0 = ut[i], a1 = ut[i + 1];
                v = a0 + fr * (a1 - a0);
            }
            s = (p[0] + e->parameters.uoff) + v;
            float w = e->parameters.u_f0s; /* u_f0s: unvoiced harmonics only */
            s = s + w * log2f(f32);
        }
        *out = s;
        float fc = e->parameters.hp_fc, comp = e->parameters.hp_comp;
        if (fc > 0.0f && comp > 0.0f && hz >= e->parameters.hpc_lo) {
            float r = hz / fc;
            float r4 = r * (r * (r * r));
            float c = comp * -0.5f;
            float q = r4 / (r4 + 1.0f);
            q = q + eps;
            *out = s + c * log2f(q);
        }
        out++;
        p++;
    }
}

static void floor_init(EncoderState *e) {
    float s0 = e->analysis_history[0].energy;
    e->noise_floor = s0;
    for (int j = 1; j < 3; j++) {
        float s1 = e->analysis_history[j].energy;
        if (s1 < s0) {
            e->noise_floor = s1;
            s0 = s1;
        }
    }
}

static void encode_imbe(EncoderState *e, int64_t cnt_old);

void analyze_frame(EncoderState *e, const int16_t *pcm) {
    float total_energy;
    float *hist = e->pcm_history;
    float *x = e->pcm_history + 864;
    memmove(hist, e->pcm_history + 160, 0xd80);

    /* input: optional biquad high-pass */
    float hp = e->parameters.hp_fc;
    if (hp > 0.0f) {
        if (!(e->input_filter.cutoff == hp)) {
            int w8 = f2i_sat((hp * 8192.0f) / 8000.0f + 0.5f);
            const float *tab = spectrum_tables().cosine_cycle.data();
            float s1 = tab[(uint32_t)w8 & 0x1fff];
            float s3 = tab[(uint32_t)(w8 + 0x1800) & 0x1fff];
            s3 = s3 * constants::kInverseSqrtTwo;
            float s5 = s3 + 1.0f;
            float s6 = s1 + 1.0f;
            float s2 = s6 * 0.5f;
            s6 = -s6;
            s1 = s1 * -2.0f;
            e->input_filter.b0 = s2 / s5;
            e->input_filter.b1 = s6 / s5;
            e->input_filter.b2 = s2 / s5;
            e->input_filter.a1 = s1 / s5;
            e->input_filter.a2 = (1.0f - s3) / s5;
            e->input_filter.cutoff = hp;
        }
        union {
            uint32_t u;
            float f;
        } tu = {0x0da24260};
        for (int i = 0; i < 160; i++) {
            float in = (float)pcm[i] * 0x1p-15f;
            float y = e->input_filter.b0 * in;
            y = y + e->input_filter.b1 * e->input_filter.x1;
            y = y + e->input_filter.b2 * e->input_filter.x2;
            y = y - e->input_filter.a1 * e->input_filter.y1;
            y = y - e->input_filter.a2 * e->input_filter.y2;
            float x1 = e->input_filter.x1, y1 = e->input_filter.y1;
            e->input_filter.x2 = x1;
            e->input_filter.x1 = in;
            e->input_filter.y1 = (tu.f > fabsf(y)) ? 0.0f : y;
            e->input_filter.y2 = (tu.f > fabsf(y1)) ? 0.0f : y1;
            x[i] = y;
        }
    } else {
        for (int i = 0; i < 160; i++)
            x[i] = (float)pcm[i] * 0x1p-15f;
    }

    /* spectra, level and pitch costs of this frame */
    int64_t cnt = e->frame_count;
    int64_t slot = cnt % 3;
    auto *h = (&e->analysis_history[slot]);
    int off = f2i_sat(e->parameters.offset), aoff = f2i_sat(e->parameters.amp_off);
    analysis_spectrum(&e->analysis_256, hist, off + 0x3b0, h->long_real, h->long_imaginary);
    analysis_spectrum(&e->analysis_160, hist, aoff + 0x3b0, h->short_real, h->short_imaginary);
    h->peak_ratio = 0.0f;
    {
        int i0 = aoff + 0x360, i1 = aoff + 0x3ff;
        if (!(i1 > i0))
            i1 = i0;
        float mx = 0.0f;
        for (int64_t i = i0; i <= i1; i++) {
            float s1 = hist[i];
            if (s1 < 0.0f)
                s1 = -s1;
            if (s1 > mx) {
                h->peak_ratio = s1;
                mx = s1;
            }
        }
    }
    float *hf = (*e).pitch_costs; /* harmonic-fit cost [120], then yin [120], then total [120] */
    analysis_harmfit(&e->analysis_256, h->long_real, h->long_imaginary, hf, &total_energy);
    memcpy(h->harmonic_fit, hf, sizeof h->harmonic_fit);
    const float c_be4 = constants::kEnergyEpsilon, c_c0c = constants::kLog2PowerToDecibels,
                c_bd8 = constants::kSpectrumEpsilon;
    h->energy = log2f(total_energy + c_be4) * c_c0c;
    analysis_yin(hist, off + 0x3b0, e->inverse_pitch_frequency, 120, 126, e->pitch_costs + 120);
    float yw = e->parameters.low_pen;
    if (e->parameters.bl_thr < 0.0f) {
        const float *re = h->long_real;
        const float *im = h->long_imaginary;
        float a = c_bd8;
        for (int i = 2; i < 17; i++) {
            a = a + re[i] * re[i];
            a = a + im[i] * im[i];
        }
        float b = c_bd8;
        for (int i = 22; i < 65; i++) {
            b = b + re[i] * re[i];
            b = b + im[i] * im[i];
        }
        float t = log2f(a / b) * c_c0c;
        int lowf = t < e->parameters.bl_thr;
        h->low_frequency = lowf;
        if (lowf)
            yw = yw * e->parameters.bl_scale;
    }
    if (e->parameters.on_db > 0.0f && cnt >= 2) {
        float d = h->energy - (&e->analysis_history[(uint64_t)(cnt + 1) % 3])->energy;
        if (d > e->parameters.on_db)
            yw = yw * e->parameters.on_lp;
    }
    {
        float w = e->parameters.yin_w;
        float *tot = hf + 240;
        for (int i = 0; i < 120; i++)
            tot[i] = (hf[i] + hf[120 + i] * w) + e->relative_log_pitch[i] * yw;
    }
    /* pitch-net feature history: 120 fit, 120 yin, 64 band log energies, level */
    auto *fh = &e->network_history[cnt % 6];
    memcpy(fh->harmonic_fit, hf, sizeof fh->harmonic_fit);
    memcpy(fh->yin, hf + 120, sizeof fh->yin);
    {
        float *be = fh->band_energy;
        float mx = constants::kNegativeSearchInfinity;
        for (int k = 0; k < 64; k++) {
            const float *re = h->long_real + 4 * k;
            const float *im = h->long_imaginary + 4 * k;
            float s = c_bd8;
            for (int j = 0; j < 4; j++) {
                s = s + re[j] * re[j];
                s = s + im[j] * im[j];
            }
            float v = log2f(s);
            be[k] = v;
            mx = v > mx ? v : mx;
        }
        for (int k = 0; k < 64; k++)
            be[k] = be[k] - mx;
        fh->energy = h->energy * constants::kOneTenth;
    }
    if (e->parameters.pn_w > 0.0f) {
        float *in = e->network_input;
        for (int i = 0; i < 6; i++) {
            int64_t m = cnt - 5 + i;
            if (m < 0)
                memset(in + i * 305, 0, 0x4c4);
            else
                memcpy(in + i * 305, &e->network_history[(uint64_t)m % 6], 0x4c4);
        }
        float *out = e->network_output;
        pitch_network_forward(in, out);
        float w = e->parameters.pn_w;
        for (int i = 0; i < 120; i++)
            hf[240 + i] = hf[240 + i] - out[i] * w;
    }
    if (e->parameters_dirty) {
        const float *lf = e->log_pitch_frequency;
        float c4c = constants::kPitchTransitionScale, c50 = constants::kNegativeLog2E;
        for (int r = 0; r < 120; r++) {
            float *tr = e->transition_costs + r * 120;
            for (int c = 0; c < 120; c++) {
                float d = lf[r] - lf[c];
                float ad = d < 0.0f ? -d : d;
                float s1 = (ad + -1.0f) * c4c;
                float s0 = 0.0f, s13 = 0.0f;
                if (fabsf(s1) < 3.0f) {
                    float j = e->parameters.oct_pen;
                    s0 = j * exp2f(s1 * (s1 * c50));
                }
                float f = ad - e->parameters.jump_free;
                if (f > 0.0f)
                    s13 = f * e->parameters.jump;
                tr[c] = s0 + s13;
            }
        }
        e->parameters_dirty = 0;
    }
    viterbi_push(&e->pitch_tracker, hf + 240, e->transition_costs);
    e->frame_count = cnt + 1;

    encode_imbe(e, cnt);
}

/* IMBE: select the pitch code from the grid, fit band voicing, then quantize the spectrum. */
static void encode_imbe(EncoderState *e, int64_t cnt_old) {
    HarmonicFit long_fit{}, short_fit{};
    auto *res = &long_fit;
    uint8_t v[56]{};
    float amps[56];
    int64_t frame = cnt_old - 2;
    if (frame < 0) {
        float warmup_amplitudes[56];
        for (float &amplitude : warmup_amplitudes)
            amplitude = -0x1.8000000000000p+3f;
        quantize_spectrum(&e->spectrum_quantizer.predictor, 0xcf, v, warmup_amplitudes,
                          e->spectrum_quantizer.fields, 0.0f);
        return;
    }
    auto *h = (&e->analysis_history[(uint64_t)frame % 3]);
    int p = viterbi_decide(&e->pitch_tracker, 2);
    if (frame == 0)
        floor_init(e);
    int gate = speech_gate(e, h->energy);
    float s10 = h->harmonic_fit[p];
    int64_t band = 0;
    const int32_t *bt = tables::voicing_band_boundaries;
    while (band < 8 && !(p < bt[band + 1]))
        band++;
    int b0 = e->imbe_pitch_codes[(int64_t)p];
    float f0 = fundamental_frequency(b0);
    int L = harmonic_count(b0);
    int K = voicing_band_count(L);
    std::memset(v, 0, sizeof v);
    int vflag = 1;
    if (!gate) {
        analysis_fit_free(&e->analysis_256, h->long_real, h->long_imaginary, L, res, f0);
        if (K >= 1) {
            int any = 0;
            uint32_t low = 0;
            const float *tA = tables::voicing_intercepts + band * 8;
            const float *tB = tables::voicing_slopes + band * 8;
            float c54 = constants::kFrequencyTo500HzBands, c58 = constants::kOneSeventh,
                  c_be4 = constants::kEnergyEpsilon;
            for (int k = 0; k < K; k++) {
                int lo = 3 * k;
                int w11 = k == K - 1 ? L : lo + 3;
                int hi = w11 < L ? w11 : L;
                if (lo >= hi)
                    continue;
                float s0 = 0.0f, s1 = 0.0f;
                for (int j = lo; j < hi; j++) {
                    s1 = s1 + res->residual_energy[j];
                    s0 = s0 + res->harmonic_energy[j];
                }
                if (s0 <= 0.0f)
                    continue;
                float s2 = (float)(w11 + lo) * 0.5f;
                s2 = s2 + 0.5f;
                s2 = f0 * s2;
                s2 = s2 * 8000.0f;
                s2 = s2 * c54;
                int bi = f2i_sat(s2);
                int b = bi < 7 ? bi : 7;
                if (bi == 0 && h->low_frequency != 0 && e->parameters.bl_v0 > 0.0f) {
                    low |= 1u << k;
                    continue;
                }
                s2 = tA[b] + s10 * tB[b];
                s2 = e->parameters.vtab_off + s2;
                s2 = e->parameters.iv_lo + s2;
                float s3 = e->parameters.iv_hi - e->parameters.iv_lo;
                s3 = s3 * (float)b;
                s3 = s3 * c58;
                s2 = s2 + s3;
                s0 = s1 / (s0 + c_be4);
                if (!(s0 < s2))
                    continue;
                any = 1;
                memset(v + lo, 1, (size_t)(uint32_t)(hi - lo));
            }
            /* low bands flagged above copy the voicing of the band above them */
            int w27 = K - 1;
            for (int i = 0; i < K; i++, w27--) {
                if (!((low >> (w27 & 31)) & 1))
                    continue;
                int top = 3 * (K - i);
                int w8 = i == 0 ? L : top;
                int w1 = w8 < L ? v[w8] : 0;
                int w9 = top - 3;
                w8 = w8 < L ? w8 : L;
                if (w9 < w8)
                    memset(v + (uint32_t)w9, w1, (size_t)(uint32_t)(w8 - w9));
            }
            if (any)
                vflag = 0;
        }
    }
    if (vflag) {
        const bool force_low_pitch = gate && e->parameters.iv_q0 > 0.0f;
        if (force_low_pitch || e->parameters.uv_b0 >= 0.0f) {
            b0 = force_low_pitch ? 0 : 0xcf;
            f0 = fundamental_frequency(b0);
            L = harmonic_count(b0);
            std::memset(v, 0, sizeof v);
        }
    }
    analysis_fit_free(&e->analysis_160, h->short_real, h->short_imaginary, L, &short_fit, f0);
    harmonic_thresholds(e, &short_fit, v, L, amps, f0);
    if (gate && L >= 1)
        for (int i = 0; i < L; i++)
            amps[i] = e->parameters.q_off + amps[i];
    if (L >= 1 && h->peak_ratio >= e->parameters.pk_thr)
        for (int i = 0; i < L; i++)
            amps[i] = amps[i] - e->parameters.pk_red;

    quantize_spectrum(&e->spectrum_quantizer.predictor, b0, v, amps, e->spectrum_quantizer.fields,
                      e->parameters.gain_bias);
}

} // namespace imbe::detail
