// SPDX-License-Identifier: GPL-3.0-or-later

#include "constants.h"
#include "core.h"
#include "spectrum_tables.h"
#include "synthesis_state.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace imbe::detail {
// Harmonic oscillators, FFT noise, pulses and overlap-add.

#define COS_TAB spectrum_tables().cosine_cycle.data() /* cos(2 pi i / 8192), 8192 entries */

#define LCG(x) ((uint32_t)(x) * 1664525u + 1013904223u)

// Convert a floating-point sample with saturation and NaN handling.
static int32_t cvt_s32(float x) {
    if (x != x)
        return 0;
    if (x >= 2147483648.0f)
        return INT32_MAX;
    if (x < -2147483648.0f)
        return INT32_MIN;
    return (int32_t)x;
}
// Convert to signed fixed point with the requested fractional precision.
static int64_t cvt_fix64(float x, int fbits) {
    double d = (double)x * (double)(1ull << fbits);
    if (d != d)
        return 0;
    if (d >= 9223372036854775808.0)
        return INT64_MAX;
    if (d < -9223372036854775808.0)
        return INT64_MIN;
    return (int64_t)d;
}
/* smulh */
static int64_t smulh(int64_t a, int64_t b) { return (int64_t)(((__int128)a * b) >> 64); }

/* the table lookup with linear interpolation, x in cycles: cos(2 pi x) */
static float cos_interp(float x) {
    const float *t = COS_TAB;
    float s = x * 8192.0f;
    int64_t i = cvt_fix64(x, 13) - (s < 0.0f);
    float fr = s - (float)i;
    float t0 = t[(uint64_t)i & 0x1fff];
    float t1 = t[(uint32_t)((int32_t)i + 1) & 0x1fff];
    return t0 + fr * (t1 - t0);
}

void synthesis_defaults(SynthesisParameters *params) {
    auto &p = *params;
    p.uv_gain = 0.85f;
    p.p_gain = 1.0f;
    p.p_len = 48.0f;
    p.p_minphase = 0;
    p.p_shift = 0;
    p.vu_fade_a = 0.0f;
    p.vu_fade_b = 160.0f;
    p.noise_off = 0;
    p.phase_init = 0;
    p.uv_top = 0;
    p.uv_lowcut = 1;
    p.phase_mode = 1;
    p.amp_log = 1;
    p.amp_hold = 0;
    p.amp_fmap = 0;
    p.noise_mode = 1;
    p.nz_kc = 64;
    p.nz_j = 0.5f;
    p.nz_white = 0;
    p.nz_g1 = 0.0f;
    p.nz_g2 = 0.15f;
    p.p_hp = 0;
    p.seed = 0;
    p.vo_a = 5.0f;
    p.vo_b = 50.0f;
    p.vi_a = 55.0f;
    p.vi_b = 90.0f;
    p.bd_a = 0.0f;
    p.bd_b = 160.0f;
    p.fg_a = 0;
    p.fg_b = 160;
    p.ag_a = 0;
    p.ag_b = 160;
}

/* clears the state (keeping the parameters), seeds the LCG, builds the windows and the initial
 * phases */
void synthesis_init(SynthesisState *s) {
    auto &state = (*s);
    const auto parameters = state.parameters;
    state = {};
    state.parameters = parameters;
    uint32_t rng = s->parameters.seed + 0x51c0de01u;
    s->rng = rng;
    for (uint32_t i = 0; i < 320; i++) {
        float x = (float)i + 0.5f;
        x = x / 640.0f;
        x = x + -0.25f;
        s->window_320[i] = cos_interp(x);
    }
    for (uint32_t i = 0; i < 80; i++) {
        float x = (float)i + 0.5f;
        x = x / 160.0f;
        x = x + -0.25f;
        s->window_80[i] = cos_interp(x);
    }
    uint32_t q = 0;
    for (uint64_t j = 0; j < 58; j++) {
        int mode = s->parameters.phase_init;
        uint64_t v;
        if (mode == 2)
            v = (uint64_t)(uint32_t)(q * (uint32_t)j) << 32;
        else if (mode == 1) {
            rng = LCG(rng);
            s->rng = rng;
            v = (uint64_t)rng << 32;
        } else
            v = 0;
        s->harmonic_phase[j] = v;
        q += 0x9000000u;
    }
}

/* 160 samples of uniform noise, rms = level */
void synthesis_comfort(SynthesisState *s, float *out, float level) {
    uint32_t rng = s->rng;
    float k = constants::kSqrtThree;
    for (int i = 0; i < 160; i++) {
        rng = LCG(rng);
        float u = (float)(rng >> 8) * (1.0f / 8388608.0f);
        u = u + -1.0f;
        out[i] = level * u * k;
    }
    s->rng = rng;
}

void synthesis_amplitudes(SynthesisState *s, const SynthesisFrame *frame, float *amp, float *band) {
    if (frame->active == 0) {
        for (int k = 0; k < 65; k++) {
            amp[k] = 0.0f;
            band[k] = 0.0f;
        }
        return;
    }
    float w0 = frame->fundamental;
    float p = 1.0f / w0;
    float g = s->parameters.uv_gain;
    g = g * sqrtf(32.0f / w0);
    for (uint32_t k = 0; k < 65; k++) {
        float x = p * ((float)k * (1.0f / 128.0f));
        x = x + 0.5f;
        int32_t l = cvt_s32(x);
        amp[k] = 0.0f;
        band[k] = 0.0f;
        if (l <= 0) {
            if (s->parameters.uv_lowcut != 0)
                continue;
            l = 1;
        }
        if (l > frame->harmonic_count)
            continue;
        float gk;
        if (k == 1)
            gk = s->parameters.nz_g1;
        else if (k <= 3)
            gk = s->parameters.nz_g2;
        else
            gk = 1.0f;
        float a = g * frame->amplitudes[(uint32_t)l];
        amp[k] = a * gk;
        band[k] = frame->unvoiced_weights[(uint32_t)l];
    }
}

void inverse_noise_transform(float *re, float *im) {
    uint32_t j = 0;
    for (int64_t i = 0; i < 128; i++) {
        if (i < (int32_t)j) {
            float a = re[i], b = im[i];
            re[i] = re[j];
            im[i] = im[j];
            re[j] = a;
            im[j] = b;
        }
        uint32_t add;
        if (!(j & 0x40))
            add = 0x40;
        else {
            uint32_t m = 0x40;
            for (;;) {
                j ^= m;
                add = m >> 1;
                if (m < 2)
                    break;
                uint32_t t = j & (m >> 1);
                m = add;
                if (!t)
                    break;
            }
        }
        j |= add;
    }
    const float *t = COS_TAB;
    for (uint32_t len = 2; len <= 128; len *= 2) {
        uint32_t half = len >> 1;
        uint32_t step = 0x2000u >> __builtin_ctz(len);
        for (uint64_t b = 0; b < 128; b += len) {
            for (uint32_t k = 0; k < half; k++) {
                float c = t[k * step];
                float sn = t[(0x1800 + k * step) & 0x1fff];
                uint32_t p = b + half + k, q = b + k;
                float xr = re[p], xi = im[p];
                float tr = c * xr + sn * xi;
                float ti = c * xi - sn * xr;
                re[p] = re[q] - tr;
                im[p] = im[q] - ti;
                re[q] = tr + re[q];
                im[q] = ti + im[q];
            }
        }
    }
}

void harmonic_weights(const SynthesisFrame *frame, const float *weight, int lowcut, float *out,
                      float top) {
    float p = 1.0f / frame->fundamental;
    for (uint32_t k = 0; k < 257; k++) {
        float h = p * ((float)k * (1.0f / 512.0f));
        int32_t l = cvt_s32(h + 0.5f);
        float v = 0.0f;
        if (!(l <= 0 && lowcut != 0)) {
            int32_t m = l > 0 ? l : 1;
            int32_t L = frame->harmonic_count;
            int ok = 1;
            if (m > L) {
                ok = 0;
                if (top > 0.0f) {
                    float fl = (float)L;
                    float lim = (fl + 0.5f) + top * fl;
                    if (h < lim) {
                        m = L;
                        ok = 1;
                    }
                }
            }
            if (ok)
                v = frame->amplitudes[m] * weight[m];
        }
        out[k] = v;
    }
}

void inverse_pulse_transform(float *re, float *im) {
    for (int i = 0; i < 512; i++)
        im[i] = -im[i];
    fft512(re, im);
    for (int i = 0; i < 512; i++) {
        re[i] = re[i] * (1.0f / 512.0f);
        im[i] = im[i] * (-1.0f / 512.0f);
    }
}

/* harmonics, phase_mode 1: one fundamental phase track, harmonic l at l times it plus its own phase
 * offset */
static void harm_track(SynthesisState *S, const SynthesisFrame *fr, float *out, int L,
                       uint64_t dprev) {
    uint64_t dcur = dprev;
    if (fr->active)
        dcur = (uint64_t)cvt_fix64(fr->fundamental, 32) << 32;
    /* the per-sample fundamental phase, frequency glides from dprev to dcur over fg_a..fg_b */
    uint64_t ph[160];
    int32_t a = S->parameters.fg_a, b = S->parameters.fg_b;
    if (a < 0)
        a = 0;
    if (b >= 160)
        b = 160;
    int32_t e, st;
    if (b > a) {
        e = b;
        st = a;
    } else {
        e = 160;
        st = 0;
    }
    int64_t slope = (int64_t)(dcur - dprev) / (int64_t)(e - st);
    int64_t hs = (int64_t)((uint64_t)slope + ((uint64_t)slope >> 63)) >> 1;
    uint64_t acc = S->fundamental_phase;
    uint64_t f = dprev;
    for (int64_t n = 0; n < 160; n++) {
        ph[n] = acc;
        uint64_t x0 = f + hs, x1 = f + slope;
        if (n >= e) {
            x1 = f;
            x0 = dcur;
        }
        if ((uint64_t)n < (uint64_t)(uint32_t)st)
            x0 = dprev;
        else
            f = x1;
        acc = x0 + acc;
    }
    S->fundamental_phase = acc;

    const SynthesisFrame *pv = &S->previous; /* previous frame */
    for (int64_t l = 1; l <= L; l++) {
        int hp = pv->active ? l <= pv->harmonic_count : 0;
        int hc = fr->active ? l <= fr->harmonic_count : 0;
        float mp = hp ? pv->amplitudes[l] : 0.0f;
        float mc = hc ? fr->amplitudes[l] : 0.0f;
        float vp = hp ? pv->voicing[l] : 0.0f;
        float vc = hc ? fr->voicing[l] : 0.0f;
        if (vp == 0.0f && vc == 0.0f)
            continue;
        int both = hp & hc;
        if (both && S->parameters.amp_fmap && vp > 0.0f && vc > 0.0f) {
            /* previous amplitude read at the frequency of harmonic l of this frame */
            float x = (float)(uint32_t)l;
            x = fr->fundamental * x;
            x = x / pv->fundamental;
            int32_t i = cvt_s32(x);
            float fr_ = x - (float)cvt_s32(x);
            if (i < 1)
                fr_ = 0.0f;
            i = i > 1 ? i : 1;
            int32_t Lp = pv->harmonic_count;
            float fk = i < Lp ? fr_ : 0.0f;
            i = i < Lp ? i : Lp;
            mp = pv->amplitudes[(int64_t)i];
            if (fk > 0.0f && mp > 0.0f && pv->amplitudes[((int64_t)i + 1)] > 0.0f) {
                float l0 = log2f(mp);
                float l1 = log2f(pv->amplitudes[((int64_t)i + 1)]);
                float l0b = log2f(pv->amplitudes[(int64_t)i]);
                float y = l1 - l0b;
                y = fk * y;
                y = l0 + y;
                mp = exp2f(y);
            }
        }
        if (!hp || (vp == 0.0f && S->parameters.amp_hold))
            mp = mc;
        if (!hc || (S->parameters.amp_hold && vc == 0.0f))
            mc = mp;
        float lo, hi;
        if (!both) {
            lo = S->parameters.bd_a;
            hi = S->parameters.bd_b;
        } else if (vc < vp) {
            lo = S->parameters.vo_a;
            hi = S->parameters.vo_b;
        } else {
            lo = S->parameters.vi_a;
            hi = S->parameters.vi_b;
        }
        float phc = (hc ? fr->phases[l] : S->previous.phases[l]);
        float php = phc;
        if (hp)
            php = S->previous.phases[l];
        float dph = phc - php;
        float rnd = dph >= 0.0f ? 0.5f : -0.5f;
        int uselog = (mc > 0.0f && mp > 0.0f) && S->parameters.amp_log != 0;
        int32_t aa = S->parameters.ag_a, ab = S->parameters.ag_b;
        if (aa < 0)
            aa = 0;
        if (ab >= 160)
            ab = 160;
        int32_t ae, as;
        if (ab > aa) {
            ae = ab;
            as = aa;
        } else {
            ae = 160;
            as = 0;
        }
        float ratio, slp;
        if (uselog) {
            float lc = log2f(mc);
            float lp = log2f(mp);
            float y = lc - lp;
            float r = 1.0f / (float)(ae - as);
            ratio = exp2f(r * y);
            slp = 0.0f;
        } else {
            float d = mc - mp;
            float r = 1.0f / (float)(ae - as);
            slp = d * r;
            ratio = 1.0f;
        }
        float dw = dph - (float)cvt_s32(dph + rnd);
        float vspan = hi - lo;
        float dv = vc - vp;
        float amp = mp;
        for (uint64_t n = 0; n < 160; n++) {
            if (n < (uint64_t)(uint32_t)as || (int64_t)n >= (int64_t)ae) {
                amp = (int64_t)n < (int64_t)ae ? amp : mc;
            } else if (uselog) {
                amp = ratio * amp;
            } else {
                amp = mp + slp * (float)(int32_t)((int32_t)n - as + 1);
            }
            float t = (float)(uint32_t)(n + 1);
            float phi = t * constants::kInverseFrameSamples;
            phi = dw * phi;
            phi = php + phi;
            float v = t - lo;
            v = v / vspan;
            v = v < 0.0f ? 0.0f : v;
            v = v > 1.0f ? 1.0f : v;
            v = dv * v;
            v = vp + v;
            uint64_t x = ph[n] * (uint64_t)l;
            int64_t po = cvt_fix64(phi, 32);
            v = v * amp;
            x = x + ((uint64_t)po << 32);
            x = x + (1ull << 50);
            x >>= 51;
            v = v * COS_TAB[x];
            out[n] = out[n] + v;
        }
    }
}

/* harmonics, phase_mode != 1: one phase accumulator per harmonic, linear frequency glide */
static void harm_accum(SynthesisState *S, const SynthesisFrame *fr, float *out, int L,
                       uint64_t dprev) {
    const SynthesisFrame *pv = &S->previous;
    int con = fr->active;
    uint64_t dcur = dprev;
    if (con)
        dcur = (uint64_t)cvt_fix64(fr->fundamental, 32) << 32;
    int64_t Lc = fr->harmonic_count, Lp = pv->harmonic_count;
    int pon = pv->active;
    float k160 = constants::kInverseFrameSamples;
    for (int64_t l = 1; l <= L; l++) {
        int pabs = !(pon != 0 && l <= Lp);
        int cabs = !(con != 0 && l <= Lc);
        float ap = 0.0f, ac = 0.0f;
        if (!pabs)
            ap = pv->amplitudes[l] * pv->voicing[l];
        if (!cabs)
            ac = fr->amplitudes[l] * fr->voicing[l];
        uint64_t fc = dcur * (uint64_t)l;
        uint64_t acc = S->harmonic_phase[l];
        uint64_t fp = dprev * (uint64_t)l;
        if (pabs)
            fp = fc;
        int64_t delta = (int64_t)(fc - fp);
        if (cabs)
            delta = 0;
        int64_t h = smulh(delta, 0x6666666666666667LL);
        int64_t step = (h >> 6) + (int64_t)((uint64_t)h >> 63);
        if (ap == 0.0f && ac == 0.0f) {
            acc = (uint64_t)step * 12800u + fp * 160u + acc;
            S->harmonic_phase[l] = acc;
            continue;
        }
        int fade = 0;
        if (ap != 0.0f && ac == 0.0f)
            fade = l > Lc ? 0 : con != 0;
        uint64_t f = (uint64_t)((h >> 7) + (int64_t)((uint64_t)h >> 63)) + fp;
        float da = ac - ap;
        da = da * k160;
        for (uint64_t n = 0; n < 160; n++) {
            float a;
            float fb = S->parameters.vu_fade_b, fa = S->parameters.vu_fade_a;
            if (fade && fb > fa) {
                float x = (float)(uint32_t)n - fa;
                float y = fb - fa;
                x = x / y;
                x = x < 0.0f ? 0.0f : x;
                x = x > 1.0f ? 1.0f : x;
                x = x * 0.5f;
                x = cos_interp(x);
                x = x * 0.5f;
                x = x + 0.5f;
                a = ap * x;
            } else {
                a = da * (float)(uint32_t)(n + 1);
                a = ap + a;
            }
            a = a * COS_TAB[(acc + (1ull << 50)) >> 51];
            out[n] = out[n] + a;
            acc = f + acc;
            f = f + (uint64_t)step;
        }
        S->harmonic_phase[l] = acc;
    }
}

/* noise_mode 1: noise in four 40-sample blocks, 128-point FFT, 80-sample sine windows, overlap-add
 */
static void noise_blocks(SynthesisState *S, const SynthesisFrame *fr, float *out) {
    float a0[65], b0[65], a1[65], b1[65], l0[65], l1[65];
    synthesis_amplitudes(S, &S->previous, a0, b0);
    synthesis_amplitudes(S, fr, a1, b1);
    int none = 1;
    for (int k = 0; k < 65; k++) {
        if (b0[k] == 0.0f && b1[k] == 0.0f)
            continue;
        float x = a0[k], y = a1[k];
        if (x == 0.0f) {
            a0[k] = y;
            x = y;
        }
        if (y == 0.0f) {
            a1[k] = x;
            y = x;
        }
        l0[k] = x > 0.0f ? log2f(x) : 0.0f;
        l1[k] = y > 0.0f ? log2f(y) : 0.0f;
        none = 0;
    }
    if (none)
        return;
    float wre[128], wim[128], re[128], im[128];
    const float *win = S->window_80;
    const float *t = COS_TAB;
    float *ola = S->overlap;
    for (int i = 0; i < 4; i++) {
        float pos = (float)(uint32_t)(40 * i + 40);
        float x = (pos - S->parameters.vo_a) / (S->parameters.vo_b - S->parameters.vo_a);
        float y = (pos - S->parameters.vi_a) / (S->parameters.vi_b - S->parameters.vi_a);
        x = x < 0.0f ? 0.0f : x;
        float gdn = x > 1.0f ? 1.0f : x;
        y = y < 0.0f ? 0.0f : y;
        float gup = y > 1.0f ? 1.0f : y;
        int white = S->parameters.nz_white;
        if (white) {
            memset(wim, 0, sizeof wim);
            for (int n = 0; n < 128; n++) {
                float v = 0.0f;
                if (n < 80) {
                    uint32_t r = LCG(S->rng);
                    S->rng = r;
                    v = (float)(r >> 8) * (1.0f / 8388608.0f);
                    v = v + -1.0f;
                    v = win[n] * v;
                }
                wre[n] = v;
            }
            inverse_noise_transform(wre, wim);
        }
        float fpos = pos * constants::kInverseFrameSamples;
        memset(re, 0, sizeof re);
        memset(im, 0, sizeof im);
        for (int k = 0; k < 63; k++) {
            uint32_t r = LCG(S->rng);
            S->rng = r;
            uint32_t ph = r >> 19;
            if ((int64_t)(k + 1) < (int64_t)S->parameters.nz_kc) {
                float j = (float)(int32_t)(ph - 4096);
                j = S->parameters.nz_j * j;
                int32_t ji = cvt_s32(j);
                uint32_t v = (uint32_t)(0xa00 * (k + 1)) + S->noise_phase[k];
                v = v + (uint32_t)ji;
                ph = v & 0x1fff;
                S->noise_phase[k] = ph;
            }
            float bp = b0[k + 1];
            if (bp == 0.0f && b1[k + 1] == 0.0f)
                continue;
            float x0 = a0[k + 1], x1 = a1[k + 1], m;
            if (x0 > 0.0f && x1 > 0.0f && S->parameters.amp_log) {
                float d = l1[k + 1] - l0[k + 1];
                d = fpos * d;
                m = exp2f(l0[k + 1] + d);
            } else {
                float d = x1 - x0;
                d = fpos * d;
                m = x0 + d;
            }
            float bc = b1[k + 1];
            float d = bc - bp;
            float g = bc > bp ? gdn : gup;
            g = d * g;
            g = bp + g;
            g = m * g;
            if (g == 0.0f)
                continue;
            float vr, vi;
            if (S->parameters.nz_white) {
                vr = g * wre[k + 1];
                vr = vr * constants::kNoiseTransformScale;
                vi = g * wim[k + 1];
                vi = vi * constants::kNoiseTransformScale;
            } else {
                vr = g * t[ph];
                vi = g * t[(ph + 0x1800) & 0x1fff];
            }
            re[k + 1] = vr;
            im[k + 1] = vi;
            re[127 - k] = vr;
            im[127 - k] = -vi;
        }
        for (int n = 0; n < 128; n++)
            im[n] = -im[n];
        inverse_noise_transform(re, im);
        for (int n = 0; n < 80; n++) {
            float w = 1.0f;
            if (!S->parameters.nz_white)
                w = win[n];
            float v = re[n] * (1.0f / 128.0f);
            v = v * w;
            int idx = 40 * i + n;
            if (idx <= 159)
                out[idx] = v + out[idx];
            else
                ola[idx - 160] = v + ola[idx - 160];
        }
    }
}

/* noise_mode 0: one 512-point FFT of random-phase noise, 320-sample window, overlap-add at
 * noise_off */
static void noise_frame(SynthesisState *S, const SynthesisFrame *fr, float *out) {
    float u[257], tmp[320], re[512], im[512];
    float g = S->parameters.uv_gain;
    g = g * sqrtf(128.0f / fr->fundamental);
    int64_t off = S->parameters.noise_off;
    harmonic_weights(fr, fr->unvoiced_weights, S->parameters.uv_lowcut, u, S->parameters.uv_top);
    int any = 0;
    for (int k = 0; k < 257; k++)
        if (u[k] != 0.0f) {
            any = 1;
            break;
        }
    if (!any)
        memset(tmp, 0, sizeof tmp);
    else {
        const float *t = COS_TAB;
        uint32_t r = S->rng;
        for (int k = 0; k < 257; k++) {
            r = LCG(r);
            if (k == 0 || k == 256) {
                re[k] = 0.0f;
                im[k] = 0.0f;
                continue;
            }
            float a = g * u[k];
            float c = a * t[r >> 19];
            re[k] = c;
            float sn = t[((r >> 19) + 0x1800) & 0x1fff];
            im[k] = a * sn;
            re[512 - k] = c;
            im[512 - k] = -(a * sn);
        }
        S->rng = r;
        inverse_pulse_transform(re, im);
        const float *w = S->window_320;
        for (int n = 0; n < 320; n++)
            tmp[n] = re[n] * w[n];
    }
    for (int64_t j = 0; j < 320; j++) {
        int64_t idx = off + j;
        if (idx <= 159)
            out[idx] = out[idx] + tmp[j];
        else
            S->overlap[idx - 160] = S->overlap[idx - 160] + tmp[j];
    }
}

/* pulses: a 512-sample pulse shape from the pulse weights (zero or minimum phase), windowed, added
 * at the frame's pulse positions */
static void pulses(SynthesisState *S, const SynthesisFrame *fr, float *out) {
    float pw[257], re[512], im[512], pulse[512];
    float g = S->parameters.p_gain;
    g = g * sqrtf(40.0f / fr->fundamental);
    harmonic_weights(fr, fr->pulse_weights, 0, pw, S->parameters.uv_top);
    for (uint32_t k = 0; k < 257; k++) {
        float f = (float)k * 15.625f;
        if (!(f < S->parameters.p_hp))
            break;
        pw[k] = 0.0f;
    }
    if (S->parameters.p_minphase) {
        float fl = constants::kSmallEpsilon, ln2 = constants::kLnTwo;
        for (int k = 0; k < 257; k++) {
            float x = fmaxf(g * pw[k], fl);
            x = log2f(x) * ln2;
            re[k] = x;
            im[k] = 0.0f;
            if (k & 0xff) {
                re[512 - k] = x;
                im[512 - k] = 0.0f;
            }
        }
        inverse_pulse_transform(re, im);
        for (int k = 1; k < 256; k++) {
            re[k] = re[k] + re[k];
            re[512 - k] = 0.0f;
        }
        memset(im, 0, sizeof im);
        fft512(re, im);
        float le = constants::kLog2E, ip = constants::kInverseTwoPi;
        for (int k = 0; k < 512; k++) {
            float m = exp2f(re[k] * le);
            float p = im[k] * ip;
            re[k] = m * cos_interp(p);
            p = p + -0.25f;
            im[k] = m * cos_interp(p);
        }
        inverse_pulse_transform(re, im);
        memset(pulse, 0, 0x400);
        memcpy(pulse + 256, re, 0x400);
    } else {
        for (int k = 0; k < 257; k++) {
            float x = g * pw[k];
            if (k == 256)
                x = 0.0f;
            re[k] = x;
            im[k] = 0.0f;
            if (k & 0xff) {
                re[512 - k] = x;
                im[512 - k] = 0.0f;
            }
        }
        inverse_pulse_transform(re, im);
        for (int n = 0; n < 512; n++)
            pulse[n] = re[n ^ 0x100];
    }
    float len = S->parameters.p_len;
    for (int n = 0; n < 512; n++) {
        float d = (float)(n - 256);
        d = n < 256 ? -d : d;
        float v = 0.0f;
        if (!(d > len)) {
            v = pulse[n];
            float x = d * 0.5f;
            x = x / len;
            x = cos_interp(x);
            x = x * 0.5f;
            x = x + 0.5f;
            v = v * x;
        }
        pulse[n] = v;
    }
    int np = fr->pulse_count;
    for (int i = 0; i < np; i++) {
        int64_t pos = (int32_t)(S->parameters.p_shift + fr->pulse_positions[i]);
        float pg = fr->pulse_gains[i];
        for (int j = 0; j < 512; j++, pos++) {
            float v = pulse[j];
            if (v == 0.0f || pos < 256)
                continue;
            if ((uint64_t)pos <= 0x19f)
                out[pos - 256] = pg * v + out[pos - 256];
            else if ((uint64_t)pos <= 0x2df)
                S->overlap[pos - 416] = pg * v + S->overlap[pos - 416];
        }
    }
}

/* one 20 ms frame: output the overlap buffer, add harmonics, noise and pulses, keep the frame for
 * the next */
void synthesis_frame(SynthesisState *s, const SynthesisFrame *frame, float *out) {
    auto *S = s;
    const auto *fr = frame;
    float *ola = S->overlap;
    for (int n = 0; n < 160; n++)
        out[n] = ola[n];
    for (int n = 0; n < 160; n++) {
        ola[n] = ola[160 + n];
        ola[160 + n] = 0.0f;
    }
    if (fr->active == 0 && S->previous.active == 0) {
        S->previous = (*fr);
        return;
    }
    int32_t lc = fr->harmonic_count, lp = S->previous.harmonic_count;
    int L = lc > lp ? lc : lp;
    const SynthesisFrame *src = S->previous.active == 0 ? fr : &S->previous;
    uint64_t dprev = (uint64_t)cvt_fix64(src->fundamental, 32) << 32;
    if (S->parameters.phase_mode == 1)
        harm_track(S, fr, out, L, dprev);
    else if (L >= 1)
        harm_accum(S, fr, out, L, dprev);
    if (S->parameters.noise_mode == 1)
        noise_blocks(S, fr, out);
    if (fr->active != 0) {
        if (S->parameters.noise_mode == 0)
            noise_frame(S, fr, out);
        if (fr->pulse_count >= 1)
            pulses(S, fr, out);
    }
    for (int n = 0; n < 160; n++) {
        if (1.0000000031710769e-30f > fabsf(out[n]))
            out[n] = 0.0f;
    }
    S->previous = (*fr);
}

} // namespace imbe::detail
