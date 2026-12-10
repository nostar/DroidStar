// SPDX-License-Identifier: GPL-3.0-or-later

#include "constants.h"
#include "core.h"
#include "decoder_state.h"
#include "native_tables.h"
#include "spectrum_tables.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <new>

namespace imbe::detail {
// IMBE stream history, concealment and PCM output filtering.

// Truncate with saturation and map NaN to zero.
static int32_t cvt_s32(double x) {
    if (x != x)
        return 0;
    if (x >= 2147483648.0)
        return INT32_MAX;
    if (x <= -2147483649.0)
        return INT32_MIN;
    return (int32_t)x;
}

static float fbits(uint32_t u) {
    float f;
    memcpy(&f, &u, 4);
    return f;
}

// Exact inherited parameter defaults; IMBE overrides are applied by the constructor.
void decoder_defaults(DecoderParameters *storage) {
    *storage = {
        0x1.0a3d700000000p+1f,  // gain
        0x1.b333340000000p-1f,  // mix_v
        0x1.0000000000000p-1f,  // mix_p
        0x1.cccccc0000000p-1f,  // q_pw
        0x1.3d70a40000000p-1f,  // q_uw
        0x1.0000000000000p+0f,  // v_gain
        0x1.b580000000000p+14f, // lim_t
        1,                      // fl_on
        0x1.3a00000000000p+6f,  // fl_knee
        0x1.3333340000000p-2f,  // fl_r
        0x1.4ccccc0000000p-1f,  // hb_a
        0x1.19999a0000000p-1f,  // hb_s
        119,                    // p_b0
        0x1.6000000000000p+6f,  // pwin
        62,                     // pwin_c
        1,                      // enh
        0x1.0000000000000p+0f,  // enh_k
        0x1.0000000000000p-1f,  // enh_beta
        0x1.3333340000000p-2f,  // enh_lo
        0x1.0000000000000p+1f,  // enh_hi
        0,                      // enh_ex
        0x1.b333340000000p-1f,  // enh_s
        0x1.3333340000000p-1f,  // enh_s_lo
        0x1.0000000000000p-3f,  // enh_fs
        3,                      // rep_max
        0x1.0000000000000p+0f,  // rep_gain
        6,                      // fec_thresh
        0x1.0000000000000p+0f,  // comfort_rms
        1,                      // pulse_on
        98,                     // pos_a
        16,                     // pos_b
        0x1.9400000000000p+6f,  // pos2_k0
        0x1.79999a0000000p+3f,  // pos2_ks
        0x1.5000000000000p+4f,  // pos2_i0
        0x1.79999a0000000p+3f,  // pos2_is
        0x1.0000000000000p+0f,  // tone_scale
        3,                      // sil_mode
        0x1.3333340000000p-2f,  // sil_gain
        1,                      // layout
        0x0.0p+0f,              // uv_db
        0x0.0p+0f,              // uv_oct
        0x0.0p+0f,              // hp_fc
        0x1.3333340000000p-2f,  // ph_gamma
        0x0.0p+0f,              // ph_c
        19,                     // ph_D
        1,                      // ph_odd
        0,                      // reserved
    };
}

DecoderState *create_decoder() {
    auto *d = new (std::nothrow) DecoderState{};
    if (!d)
        return nullptr;
    decoder_defaults(&d->parameters);
    d->parameters.hb_s = 0.0f;
    d->parameters.gain = 0x1.266666p+1f;
    synthesis_defaults(&d->synthesis.parameters);
    decoder_reset(d);
    return d;
}

void decoder_reset(DecoderState *d) {
    if (!d)
        return;
    reset_predictor(&d->imbe_predictor);
    synthesis_init(&d->synthesis);
    d->last_good_parameters = {};
    d->has_good_frame = 0;
    d->consecutive_erasures = 0;
    d->comfort_noise_active = 0;
    d->previous_limiter_gain = 1.0f;
    memset(d->highpass_history, 0, sizeof d->highpass_history);
    d->highpass_cutoff = -1.0f;
}

void destroy_decoder(DecoderState *d) { delete d; }

/* erased frame: repeat the last good parameters (amplitudes times rep_gain each time) for rep_max
 * frames, then comfort noise with the previous synthesis frame cleared. Before any good frame:
 * comfort noise at once. */
void conceal_frame(DecoderState *d, float *buf) {
    int32_t n = d->consecutive_erasures;
    d->consecutive_erasures = n + 1;
    if (d->has_good_frame != 0) {
        int32_t muted = d->comfort_noise_active;
        if (n >= d->parameters.rep_max) {
            if (muted == 0) {
                SynthesisFrame frame{};
                auto *p = &frame;

                synthesis_frame(&d->synthesis, p, buf);
                d->comfort_noise_active = 1;
                return;
            }
        } else if (muted == 0) {
            SynthesisFrame frame{};
            auto *p = &frame;
            *p = d->last_good_parameters;
            int32_t cnt = p->harmonic_count;
            float g = d->parameters.rep_gain;
            for (int32_t k = 0; k < cnt; k++)
                p->amplitudes[1 + k] = p->amplitudes[1 + k] * g;
            d->last_good_parameters = *p;
            synthesis_frame(&d->synthesis, p, buf);
            return;
        }
    }
    synthesis_comfort(&d->synthesis, buf, d->parameters.comfort_rms);
    d->synthesis.previous = {};
    d->comfort_noise_active = 1;
}

/* output: 2-stage high-pass biquad (hp_fc), frame limiter (fl_on), soft limiter (lim_t), round to
 * int16 */
void render_pcm(DecoderState *d, float *buf, int16_t *out) {
    float fc = d->parameters.hp_fc;
    if (fc > 0.0f) {
        if (!(d->highpass_cutoff == fc)) {
            float t = fc * 8192.0f;
            t = t / 8000.0f;
            t = t + 0.5f;
            int32_t i = cvt_s32(t);
            const float *T = spectrum_tables().cosine_cycle.data();
            float s = T[(uint32_t)i & 0x1fff];
            float c = T[((uint32_t)i + 0x1800) & 0x1fff];
            c = c * constants::kInverseSqrtTwo;
            float a0 = c + 1.0f;
            float s5 = s + 1.0f;
            d->highpass_coefficients.b1 = -s5 / a0;
            const float *C = tables::highpass_design;
            float l0 = s5 * C[0], l1 = s * C[1];
            l0 = l0 / a0;
            l1 = l1 / a0;
            d->highpass_coefficients.b0 = l0;
            d->highpass_coefficients.b2 = l0;
            d->highpass_coefficients.a1 = l1;
            d->highpass_coefficients.a2 = (1.0f - c) / a0;
            d->highpass_cutoff = fc;
        }
        const float th = fbits(0x0da24260);
        for (int st = 0; st < 2; st++) {
            float *z = (d->highpass_history + 4 * st);
            for (int i = 0; i < 160; i++) {
                float x = buf[i];
                float y = x * d->highpass_coefficients.b0;
                float p0 = d->highpass_coefficients.b1 * z[0],
                      p1 = d->highpass_coefficients.b2 * z[1];
                y = y + p0;
                y = y + p1;
                float q0 = d->highpass_coefficients.a1 * z[2],
                      q1 = d->highpass_coefficients.a2 * z[3];
                y = y - q0;
                y = y - q1;
                float oz0 = z[0], oz2 = z[2];
                z[0] = x;
                z[1] = oz0;
                z[2] = fabsf(y) < th ? 0.0f : y;
                z[3] = fabsf(oz2) < th ? 0.0f : oz2;
                buf[i] = y;
            }
        }
    }
    if (d->parameters.fl_on != 0) {
        float e = 0.0f;
        for (int i = 0; i < 160; i++) {
            float q = buf[i] * buf[i];
            e = e + q;
        }
        float k9 = constants::kInverseFrameSamples;
        e = e * k9;
        float db = 0.0f, g = 1.0f;
        if (e > 1.0f)
            db = log2f(e) * constants::kLog2PowerToDecibels;
        float knee = d->parameters.fl_knee;
        if (db > knee) {
            float t = db - knee;
            t = t * d->parameters.fl_r;
            t = knee + t;
            t = t - db;
            t = t * constants::kDecibelsToLog2Amplitude;
            g = exp2f(t);
        }
        for (uint32_t i = 0; i < 160; i++) {
            float r = (float)(i + 1) * k9;
            float g0 = d->previous_limiter_gain;
            float dg = g - g0;
            r = r * dg;
            r = g0 + r;
            buf[i] = buf[i] * r;
        }
        d->previous_limiter_gain = g;
    }
    float t = d->parameters.lim_t;
    int on = !(t <= 0.0f);
    float den = constants::kPcmPeak - t;
    for (int i = 0; i < 160; i++) {
        float x = buf[i];
        int neg = x < 0.0f;
        float ax = neg ? -x : x;
        if (on && !(t >= ax)) {
            float v = ax - t;
            v = v / den;
            float w = v * den;
            v = v + 1.0f;
            v = w / v;
            v = t + v;
            x = neg ? -v : v;
        }
        int ge = x >= 32767.0f, le = -32768.0f >= x;
        if (!ge && !le) {
            float h = x >= 0.0f ? 0.5f : -0.5f;
            out[i] = (int16_t)(uint16_t)cvt_s32(x + h);
        } else
            out[i] = le && !ge ? -32768 : 32767;
    }
}

} // namespace imbe::detail
