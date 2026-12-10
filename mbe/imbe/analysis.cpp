// SPDX-License-Identifier: GPL-3.0-or-later

#include "analysis_state.h"
#include "constants.h"
#include "core.h"
#include "native_tables.h"
#include "spectrum_tables.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace imbe::detail {
/* Encoder analysis and quantising: window setup, spectrum, YIN pitch, harmonic fit, Viterbi pitch
 * tracker, pitch tracking and the pitch network. */

static inline float fbits(uint32_t u) {
    float f;
    memcpy(&f, &u, 4);
    return f;
}

// Truncate toward zero, saturating at the integer limits; map NaN to zero.
static inline int32_t cvtzs(float x) {
    if (x != x)
        return 0;
    if (x >= 2147483648.0f)
        return INT32_MAX;
    if (x <= -2147483648.0f)
        return INT32_MIN;
    return (int32_t)x;
}

// Window transforms and per-candidate harmonic projection weights.

/* windowed 512-point spectrum of x around `center`; first 257 bins out */
void analysis_spectrum(const AnalysisState *win, const float *x, int center, float *re, float *im) {
    int n = win->half_window_length;
    const float *w = win->window;
    float br[512], bi[512];
    memset(br, 0, sizeof br);
    memset(bi, 0, sizeof bi);
    for (int k = 0; k < n; k++) {
        br[k] = x[center + k] * w[n + k];
        br[512 - n + k] = x[center - n + k] * w[k];
    }
    fft512(br, bi);
    for (int k = 0; k < 257; k++) {
        re[k] = br[k];
        im[k] = bi[k];
    }
}

/* per-band harmonic fit: out[b] = 1 - (sum of projected harmonic energy) / total energy */
void analysis_harmfit(const AnalysisState *an, const float *re, const float *im, float *out,
                      float *energy) {
    float e = 0.0f;
    for (int i = 0; i < 244; i += 4) {
        float l[4];
        for (int j = 0; j < 4; j++)
            l[j] = re[i + j] * re[i + j] + im[i + j] * im[i + j];
        e = e + l[0];
        e = e + l[1];
        e = e + l[2];
        e = e + l[3];
    }
    float et = e + constants::kSpectrumEpsilon;
    *energy = et;
    int nb = an->band_count;
    if (nb < 1)
        return;
    float inv = 1.0f / et;
    const int32_t *bs = an->band_start;
    int h = bs[0];
    for (int b = 0; b < nb; b++) {
        int h1 = bs[b + 1];
        float acc = 0.0f;
        for (; h < h1; h++) {
            int cnt = an->harmonic_bin_count[h];
            float ar = 0.0f, ai = 0.0f;
            if (cnt >= 1) {
                const float *w = an->window_weights + an->harmonic_weight_offset[h];
                int st = an->harmonic_bin_start[h];
                for (int k = 0; k < cnt; k++) {
                    ar = ar + re[st + k] * w[k];
                    ai = ai + w[k] * im[st + k];
                }
            }
            acc = acc + (ar * ar + ai * ai) * an->harmonic_gain[h];
        }
        out[b] = 1.0f - inv * acc;
        // Advance to the next band even when this band has no harmonics.
        h = h1;
    }
}

/* YIN cumulative-mean-normalised difference, interpolated at fractional lags */
void analysis_yin(const float *x, int center, const float *lags, int nlags, int maxlag,
                  float *out) {
    float d[163], c[161];
    if (maxlag >= 0) {
        const float *base = x + center + (-(maxlag / 2)) - 100;
        for (int tau = 0; tau <= maxlag; tau++) {
            float s = 0.0f;
            for (int i = 0; i < 200; i += 4) {
                float l[4];
                for (int j = 0; j < 4; j++) {
                    float v = base[i + j] - base[tau + i + j];
                    l[j] = v * v;
                }
                s = s + l[0];
                s = s + l[1];
                s = s + l[2];
                s = s + l[3];
            }
            d[tau] = s;
        }
        c[0] = 1.0f;
        if (maxlag != 0) {
            float s = 0.0f;
            for (unsigned tau = 1; tau <= (unsigned)maxlag; tau++) {
                s = s + d[tau];
                c[tau] = d[tau] / (s / (float)tau + constants::kSpectrumEpsilon);
            }
        }
    } else
        c[0] = 1.0f;
    for (int i = 0; i < nlags; i++) {
        float L = lags[i];
        int k = cvtzs(L);
        float v;
        if (maxlag > k) {
            float fr = L - (float)k;
            v = c[k] + fr * (c[k + 1] - c[k]);
        } else
            v = c[maxlag];
        out[i] = v;
    }
}

/* harmonic fit at a free f0 (fraction of the sample rate): each harmonic gets the bins that round
 * to it, weighted by the interpolated window spectrum. Returns the summed fitted energy; fills res
 * when it is not nullptr. */
float analysis_fit_free(const AnalysisState *an, const float *re, const float *im, int nharm,
                        HarmonicFit *res, float f0) {
    float er8[8] = {0}, en8[8] = {0};
    float total = 0.0f;
    if (res) {
        *res = {};
        res->harmonic_count = nharm;
    }
    if (nharm >= 1) {
        const float *tab = an->window_spectrum;
        float sp = f0 * 512.0f;
        int next = 0;
        float W[64];
        for (unsigned k = 1; k <= (unsigned)nharm; k++) {
            float fk = (float)k;
            int band = cvtzs(f0 * (fk * 16.0f));
            band = band < 7 ? band : 7;
            int b0, n = 0, empty = 1;
            float wsum = 0.0f, ar = 0.0f, ai = 0.0f;
            if (next > 243) {
                b0 = next;
            } else {
                int b = next;
                for (; b < 244; b++) {
                    int hk = cvtzs((float)b / sp + 0.5f);
                    if ((long)k <= (long)hk)
                        break;
                }
                if (b >= 244) {
                    next = 244;
                    b0 = 244;
                } else {
                    b0 = b;
                    float c0 = sp * fk;
                    int c = b;
                    for (; c < 244; c++) {
                        float fc = (float)c;
                        int hk = cvtzs(fc / sp + 0.5f);
                        if ((long)k != (long)(uint32_t)hk)
                            break;
                        if (n > 63)
                            break;
                        float p = (fc - c0) * 16.0f + 256.0f;
                        float v;
                        if (p <= 0.0f)
                            v = tab[0];
                        else if (p >= 512.0f)
                            v = an->window_spectrum[512];
                        else {
                            int i = cvtzs(p);
                            float fr = p - (float)cvtzs(p);
                            v = tab[i] + fr * (tab[i + 1] - tab[i]);
                        }
                        W[n++] = v;
                        wsum = wsum + v * v;
                    }
                    next = c;
                    if (n != 0) {
                        for (int i = 0; i < n; i++) {
                            ar = ar + re[b0 + i] * W[i];
                            ai = ai + W[i] * im[b0 + i];
                        }
                        empty = 0;
                    }
                }
            }
            float inv = 1.0f / (wsum + constants::kSpectrumEpsilon);
            if (res) {
                float a = inv * ar, q = inv * ai;
                float err = 0.0f, en = 0.0f;
                if (!empty) {
                    for (int i = 0; i < n; i++) {
                        float r = re[b0 + i], s = im[b0 + i], ww = W[i];
                        float e1 = r - a * ww;
                        float e2 = s - q * ww;
                        err = err + (e1 * e1 + e2 * e2);
                        en = en + (r * r + s * s);
                    }
                    er8[band] = err + er8[band];
                    en8[band] = en + en8[band];
                    res->band_present[band] = 1;
                }
                res->residual_energy[(k - 1)] = err;
                res->harmonic_energy[(k - 1)] = en;
                res->log_amplitudes[(k - 1)] =
                    log2f(sqrtf(q * q + a * a) + constants::kCorrelationEpsilon);
                res->log_energy[(k - 1)] =
                    log2f(sqrtf(en / fmaxf(wsum, constants::kSpectrumEpsilon)) +
                          constants::kCorrelationEpsilon);
            }
            total = total + inv * (ai * ai + ar * ar);
        }
    }
    if (res) {
        for (int b = 0; b < 8; b++) {
            res->band_energy[b] = en8[b];
            res->band_ratio[b] =
                res->band_present[b] ? er8[b] / (en8[b] + constants::kEnergyEpsilon) : 0.0f;
        }
    }
    return total;
}

// Scores and a ring of backpointers for the delayed pitch decision.

void viterbi_reset(PitchTracker *v, int nstates, int depth) {
    (*v) = {};
    v->state_count = nstates;
    v->depth = depth < 4 ? depth : 4;
}

/* trans[i * n + j]: cost of moving from state i to state j */
void viterbi_push(PitchTracker *v, const float *cost, const float *trans) {
    int n = v->state_count;
    int count = v->frame_count;
    float *score = v->scores;
    if (count == 0) {
        for (int i = 0; i < n; i++)
            score[i] = cost[i];
        v->frame_count = 1;
        return;
    }
    if (n >= 1) {
        int depth1 = v->depth + 1;
        uint8_t *bp = v->backpointers + (long)(count % depth1) * 120;
        float tmp[124];
        float mn = constants::kLargeError;
        for (int j = 0; j < n; j++) {
            float best = constants::kLargeError;
            int arg = 0;
            for (int i = 0; i < n; i++) {
                float c = score[i] + trans[(long)i * n + j];
                if (c < best) {
                    best = c;
                    arg = i;
                }
            }
            bp[j] = (uint8_t)arg;
            best = best + cost[j];
            tmp[j] = best;
            if (best < mn)
                mn = best;
        }
        for (int i = 0; i < n; i++)
            score[i] = tmp[i] - mn;
    }
    v->frame_count = v->frame_count + 1;
}

/* best state now, traced back `lag` frames */
int viterbi_decide(const PitchTracker *v, int lag) {
    int n = v->state_count;
    const float *score = v->scores;
    int arg = 0;
    float best = constants::kLargeError;
    for (int i = 0; i < n; i++)
        if (score[i] < best) {
            best = score[i];
            arg = i;
        }
    int count = v->frame_count;
    int lim = count + ~lag;
    int depth1 = v->depth + 1;
    for (int t = count - 1; t > lim; t--)
        arg = v->backpointers[(long)(t % depth1) * 120 + arg];
    return arg;
}

/* pack the 9 quantiser fields into the 49-bit frame by the bit-position table; rotate == 1 moves
 * bit 40 behind bits 41..43 */

/* insert (v, id) into the ascending best-cap list vals/ids of length *n */

// Interpolate the window spectrum at p, measured in sixteenths of an FFT bin.
static float an_tab_at(const AnalysisState *an, float p) {
    const float *tab = an->window_spectrum;
    if (p <= 0.0f)
        return tab[0];
    if (p >= 512.0f)
        return an->window_spectrum[512];
    int i = cvtzs(p);
    float fr = p - (float)cvtzs(p);
    return tab[i] + fr * (tab[i + 1] - tab[i]);
}

/* analysis setup for one window: the window's transform sampled at 1/16 bin (cosine table
 * samples), then per pitch candidate j (f0s[j] as a fraction of the sample rate, nh[j]
 * harmonics) the bins of each harmonic and their window weights, then the 14 fixed silence bands */
void hwin_init(AnalysisState *an, const float *win, int wlen, const float *f0s, const int *nh,
               int nbands) {
    (*an) = {};
    int half = wlen / 2;
    an->window_length = wlen;
    an->half_window_length = half;
    an->window = win;
    an->band_count = nbands;
    const float *cs = spectrum_tables().cosine_cycle.data();
    float *tab = an->window_spectrum;
    for (int m = -256; m <= 256; m++) {
        float s = 0.0f;
        for (int i = 0; i < wlen; i++)
            s = s + win[i] * cs[(uint32_t)(m * (i - half)) & 0x1fff];
        tab[m + 256] = s;
    }
    int h = 0, woff = 0;
    for (int j = 0; j < nbands; j++) {
        float f0 = f0s[j];
        int n = nh[j];
        an->band_start[j] = h;
        if (n < 1)
            continue;
        int next = 0;
        float sp = f0 * 512.0f;
        for (int k = 1;; k++) {
            int b0, cnt = 0, c;
            float wen;
            if (next > 243) {
                b0 = next;
                c = next;
                wen = constants::kSpectrumEpsilon;
            } else {
                int b = next;
                for (; b < 244; b++)
                    if (k <= cvtzs((float)b / sp + 0.5f))
                        break;
                if (b >= 244) {
                    b0 = 244;
                    c = 244;
                    wen = constants::kSpectrumEpsilon;
                } else {
                    b0 = b;
                    float c0 = sp * (float)(unsigned)k;
                    float *w = an->window_weights + woff;
                    wen = 0.0f;
                    for (c = b; c < 244; c++) {
                        float fc = (float)c;
                        if (k != cvtzs(fc / sp + 0.5f))
                            break;
                        float v = an_tab_at(an, (fc - c0) * 16.0f + 256.0f);
                        w[cnt++] = v;
                        wen = wen + v * v;
                    }
                    wen = wen + constants::kSpectrumEpsilon;
                }
            }
            an->harmonic_bin_start[h] = (int16_t)b0;
            an->harmonic_bin_count[h] = (int16_t)cnt;
            an->harmonic_weight_offset[h] = woff;
            an->harmonic_window_energy[h] = wen;
            an->harmonic_gain[h] = 1.0f / wen;
            woff = cnt + woff;
            h++;
            next = c;
            if (k == n)
                break;
        }
    }
    an->band_start[nbands] = h;
    /* silence bands b = 1..14: the bins i (0..256) with (int)(i/16 + 0.5) == b */
    for (int b = 1; b < 15; b++) {
        float c0 = (float)(unsigned)b * 16.0f;
        float s = 0.0f;
        int cnt = 0, first = -1;
        for (int i = 0; i < 257; i++) {
            if (b != cvtzs((float)i * 0.0625f + 0.5f))
                continue;
            float v = an_tab_at(an, ((float)i - c0) * 16.0f + 256.0f);
            if (first < 0)
                first = i;
            s = s + v * v;
            cnt++;
        }
        an->silence_bin_start[b - 1] = (int16_t)first;
        an->silence_bin_count[b - 1] = (int16_t)cnt;
        an->silence_energy[b - 1] = s;
    }
}

static int8_t pn_q8(float x) {
    x = x + (x >= 0.0f ? 0.5f : -0.5f);
    int q = cvtzs(x);
    q = q > -127 ? q : -127;
    q = q < 127 ? q : 127;
    return (int8_t)q;
}

void pitch_network_forward(const float *in, float *out) {
    const float *mean = tables::pitch_input_mean, *istd = tables::pitch_input_inverse_stddev;
    const float k0 = constants::kPitchNetworkInputScale, k1 = constants::kPitchNetworkLayerOneScale,
                k2 = constants::kPitchNetworkLayerTwoScale;
    const float k3 = constants::kPitchNetworkOutputScale;
    int8_t q0[1830], q1[160], q2[96];
    float h1[160], h2[96];
    for (int i = 0; i < 1830; i++) {
        int j = i % 305;
        q0[i] = pn_q8((in[i] - mean[j]) * istd[j] * k0);
    }
    const int8_t *w1 = tables::pitch_layer_one_weights;
    const float *b1 = tables::pitch_layer_one_bias, *s1 = tables::pitch_layer_one_scale;
    for (int o = 0; o < 160; o++) {
        int32_t acc = 0;
        for (int i = 0; i < 1830; i++)
            acc += q0[i] * w1[o * 1830 + i];
        float y = b1[o] + (s1[o] * k1) * (float)acc;
        h1[o] = y < 0.0f ? 0.0f : y;
    }
    for (int o = 0; o < 160; o++)
        q1[o] = pn_q8(h1[o] * fbits(0x40a33a3a));
    const int8_t *w2 = tables::pitch_layer_two_weights;
    const float *b2 = tables::pitch_layer_two_bias, *s2 = tables::pitch_layer_two_scale;
    for (int o = 0; o < 96; o++) {
        int32_t acc = 0;
        for (int i = 0; i < 160; i++)
            acc += q1[i] * w2[o * 160 + i];
        float y = b2[o] + (s2[o] * k2) * (float)acc;
        h2[o] = y < 0.0f ? 0.0f : y;
    }
    for (int o = 0; o < 96; o++)
        q2[o] = pn_q8(h2[o] * fbits(0x40e532a3));
    const int8_t *w3 = tables::pitch_output_weights;
    const float *b3 = tables::pitch_output_bias, *s3 = tables::pitch_output_scale;
    for (int o = 0; o < 121; o++) {
        int32_t acc = 0;
        for (int i = 0; i < 96; i++)
            acc += q2[i] * w3[o * 96 + i];
        out[o] = b3[o] + (s3[o] * k3) * (float)acc;
    }
    float m = constants::kNegativeLargeError;
    for (int o = 0; o < 121; o++)
        m = out[o] > m ? out[o] : m;
    const float kl = constants::kLog2E;
    float s = 0.0f;
    for (int o = 0; o < 121; o++)
        s = s + exp2f((out[o] - m) * kl);
    float off = m + log2f(s) * constants::kLnTwo;
    for (int o = 0; o < 121; o++)
        out[o] = out[o] - off;
}

} // namespace imbe::detail
