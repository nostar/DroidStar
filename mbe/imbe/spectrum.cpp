// SPDX-License-Identifier: GPL-3.0-or-later

#include "constants.h"
#include "core.h"
#include "decoder_state.h"
#include "encoder_state.h"
#include "spectrum_tables.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace imbe::detail {
// IMBE bit packing and harmonic spectrum quantization.

void pack_frame(const std::int32_t *fields, uint8_t *out) {
    const int *f = fields;
    uint8_t bits[88] = {0};
    for (int i = 0; i < 6; i++)
        bits[i] = ((uint32_t)f[0] >> (7 - i)) & 1;
    bits[85] = ((uint32_t)f[0] >> 1) & 1;
    bits[86] = f[0] & 1;
    const int *map = spectrum_tables().wire_bit_map[f[1] - kMinimumHarmonics].data();
    for (int i = 0; i < 79; i++)
        bits[i + 6] = ((uint32_t)f[3 + map[2 * i]] >> (map[2 * i + 1] & 31)) & 1;
    memset(out, 0, 11);
    for (int i = 0; i < 88; i++)
        out[i / 8] |= bits[i] << (7 - (i & 7));
}

int unpack_frame(const uint8_t *in, std::int32_t *fields) {
    int *f = fields;
    uint8_t bits[88];
    for (int i = 0; i < 88; i++)
        bits[i] = (in[i / 8] >> (7 - (i & 7))) & 1;
    memset(f, 0, 0xf4);
    for (int i = 0; i < 6; i++)
        f[0] |= bits[i] << (7 - i);
    f[0] |= bits[85] << 1 | bits[86];
    if (f[0] >= 208)
        return (f[0] & ~3) == 216 ? 1 : -1;
    f[1] = (int)((float)((2 * f[0] + 81) >> 3) * constants::kHarmonicLimitScale);
    if (f[1] < kMinimumHarmonics || f[1] > kMaximumHarmonics)
        return -1;
    f[2] = f[1] > 36 ? 12 : ((f[1] + 2) & 255) * 171 >> 9;
    const int *map = spectrum_tables().wire_bit_map[f[1] - kMinimumHarmonics].data();
    for (int i = 0; i < 79; i++)
        f[3 + map[2 * i]] |= bits[i + 6] << (map[2 * i + 1] & 31);
    return 0;
}

/* Resample the previous log spectrum and apply the harmonic-count-dependent predictor weight. */
void predict_spectrum(const SpectrumPredictor *st, int L, float *out) {
    const auto &predictor = *st;
    float p[58];
    memcpy(p, predictor.log_amplitudes, sizeof p);
    float w = L < 16 ? constants::kPredictorMinimumWeight
              : L > 24
                  ? constants::kPredictorMaximumWeight
                  : (float)L * constants::kPredictorWeightSlope + constants::kPredictorWeightOffset;
    int prev = predictor.harmonic_count;
    if (L > prev)
        for (int i = prev + 1; i <= L; i++)
            p[i] = p[prev];
    float ratio = (float)prev / (float)L;
    for (int i = 1; i <= L; i++) {
        float x = ratio * (float)i;
        int k = (int)x;
        float t = x - (float)k;
        float a = w * (1.0f - t), b = w * t;
        a = a * p[k];
        b = b * p[(k < 56 ? k : 56) + 1];
        out[i - 1] = a + b;
    }
}

void dequantize_spectrum(SpectrumPredictor *st, const std::int32_t *fields, HarmonicFrame *out) {
    auto &predictor = *st;
    const int *f = fields;
    int L = f[1], row = L - kMinimumHarmonics;
    float c[6], band[6], a[58], pred[58], spec[58];
    const float *steps = spectrum_tables().quantizer_steps[row].data();
    const float *dct = spectrum_tables().cosine_transforms.data();
    c[0] = spectrum_tables().gain_levels[f[5]];
    for (int i = 0; i < 5; i++)
        c[i + 1] =
            steps[2 * i + 1] * ((float)f[6 + i] - (float)(1 << ((int)steps[2 * i] - 1)) + 0.5f);
    for (int i = 0; i < 6; i++) {
        float sum = 0;
        for (int j = 0; j < 6; j++)
            sum = sum + dct[1620 + i * 18 + j] * c[j];
        band[i] = sum;
    }
    const int *sizes = spectrum_tables().band_sizes[row].data();
    const int *alloc = spectrum_tables().residual_bit_allocations[row].data();
    int pos = 0, idx = 8;
    for (int b = 0; b < 6; b++) {
        int n = sizes[b];
        a[0] = band[b];
        for (int j = 0; j < n - 1; j++) {
            int bits = alloc[idx + j - 8];
            a[j + 1] = bits ? (spectrum_tables().residual_steps[bits - 1] *
                               spectrum_tables().residual_weights[j]) *
                                  ((float)f[3 + idx + j] - (float)(1 << (bits - 1)) + 0.5f)
                            : 0;
        }
        if (n > 1)
            idx += n - 1;
        for (int i = 0; i < n; i++) {
            float sum = 0;
            for (int j = 0; j < n; j++)
                sum = sum + dct[(n - 1) * 324 + i * 18 + j] * a[j];
            spec[pos++] = sum;
        }
    }
    predict_spectrum(st, L, pred);
    float mean = 0;
    for (int i = 0; i < L; i++)
        mean = mean + pred[i];
    std::memset(predictor.log_amplitudes, 0, sizeof predictor.log_amplitudes);
    if (L > 0) {
        mean = mean / (float)L;
        for (int i = 0; i < L; i++)
            predictor.log_amplitudes[1 + i] = (spec[i] + pred[i]) - mean;
    }
    predictor.harmonic_count = L;
    if (!out)
        return;
    auto &frame = *out;
    frame = {};
    frame.fundamental = 2.0f / ((float)f[0] + 39.5f);
    frame.angular_frequency = frame.fundamental * constants::kTwoPi;
    frame.harmonic_count = L;
    for (int i = 0; i < L; i++) {
        int k = i / 3;
        if (k >= f[2] - 1)
            k = f[2] - 1;
        frame.voiced[i] = ((uint32_t)f[4] >> ((f[2] - 1 - k) & 31)) & 1;
        frame.log_amplitudes[i] = predictor.log_amplitudes[1 + i];
    }
}

/* Rounded scalar index, clipped to the bit allocation. */
static int quant_index(float x, int bits) {
    float y = (x + (float)(1 << (bits - 1))) - 0.5f;
    y = y + (y >= 0 ? 0.5f : -0.5f);
    int v = std::isnan(y) ? 0 : y >= 2147483648.0f ? INT32_MAX : y < -2147483648.0f ? INT32_MIN : (int)y;
    int top = (1 << bits) - 1;
    return v > top ? top : v < 0 ? 0 : v;
}

void quantize_spectrum(SpectrumPredictor *st, int b0, const uint8_t *v, const float *amps,
                       std::int32_t *out, float gain) {
    int *f = out;
    memset(out, 0, 0xf4);
    int L = harmonic_count(b0), K = voicing_band_count(L), row = L - kMinimumHarmonics;
    f[0] = b0;
    f[1] = L;
    f[2] = K;
    for (int k = 0; k < K; k++)
        if (k * 3 < L && v[k * 3])
            f[4] |= 1 << (K - 1 - k);
    float pred[58], residual[58], a[18], band[6], c[6], mean = 0;
    predict_spectrum(st, L, pred);
    for (int i = 0; i < L; i++)
        mean = mean + pred[i];
    if (L > 0) {
        mean = mean / (float)L;
        for (int i = 0; i < L; i++)
            residual[i] = mean + ((gain + amps[i]) - pred[i]);
    }
    const float *dct = spectrum_tables().cosine_transforms.data();
    const int *sizes = spectrum_tables().band_sizes[row].data();
    const int *alloc = spectrum_tables().residual_bit_allocations[row].data();
    int pos = 0, idx = 8;
    for (int b = 0; b < 6; b++) {
        int n = sizes[b];
        if (n > 0) {
            float inv = 1.0f / (float)n;
            for (int i = 0; i < n; i++) {
                float sum = 0;
                for (int j = 0; j < n; j++)
                    sum = sum + residual[pos + j] * dct[(n - 1) * 324 + j * 18 + i];
                sum = inv * sum;
                a[i] = (i == 0 ? 1.0f : 0.5f) * sum;
            }
            band[b] = a[0];
            for (int j = 0; j < n - 1; j++) {
                int bits = alloc[idx + j - 8];
                f[3 + idx + j] =
                    bits ? quant_index(a[j + 1] / (spectrum_tables().residual_steps[bits - 1] *
                                                   spectrum_tables().residual_weights[j]),
                                       bits)
                         : 0;
            }
            if (n > 1)
                idx += n - 1;
        } /* Every band in the legal L=9..56 tables is nonempty. */
        pos += n;
    }
    for (int i = 0; i < 6; i++) {
        float sum = 0;
        for (int j = 0; j < 6; j++)
            sum = sum + band[j] * dct[1620 + j * 18 + i];
        sum = sum * constants::kInverseFactorialThree;
        c[i] = (i == 0 ? 1.0f : 0.5f) * sum;
    }
    float best = constants::kLargeError;
    int code = 0;
    for (int i = 0; i < 64; i++) {
        float e = spectrum_tables().gain_levels[i] - c[0];
        e = e < 0 ? -e : e;
        if (e < best) {
            best = e;
            code = i;
        }
    }
    f[5] = code;
    const float *steps = spectrum_tables().quantizer_steps[row].data();
    for (int i = 0; i < 5; i++)
        f[6 + i] = quant_index(c[i + 1] / steps[2 * i + 1], (int)steps[2 * i]);
    dequantize_spectrum(st, out, nullptr);
}

int encode_frame(EncoderState *e, const int16_t *pcm, uint8_t *out) {
    if (!e || !pcm || !out)
        return -1;
    analyze_frame(e, pcm);
    pack_frame(e->spectrum_quantizer.fields, out);
    return 0;
}

/* Convert dequantised harmonics to the common synthesiser parameter block. */
void make_synthesis_parameters(DecoderState *d, const HarmonicFrame *fr, SynthesisFrame *p) {
    const auto &frame = *fr;
    auto &parameters = *p;
    int L = frame.harmonic_count;
    float amps[59];
    float uv =
        exp2f((d->parameters.uv_db + d->parameters.uv_oct * log2f(frame.fundamental * 32.0f)) *
              constants::kDecibelsToLog2Amplitude);
    parameters = {};
    parameters.active = 1;
    parameters.fundamental = frame.fundamental;
    parameters.harmonic_count = L;
    for (int i = 0; i < L; i++)
        amps[i + 1] = exp2f(frame.log_amplitudes[i]);
    for (int i = 0; i < L; i++) {
        float sum = 0;
        int step = d->parameters.ph_odd ? 2 : 1;
        for (int j = 0; j < d->parameters.ph_D; j += step) {
            float hi = i + j + 2 <= L ? frame.log_amplitudes[1 + i + j] + d->parameters.ph_c : 0;
            float lo = i - j >= 1 ? frame.log_amplitudes[i - j - 1] + d->parameters.ph_c : 0;
            sum = sum + (hi - lo) * spectrum_tables().phase_weights[j + 1];
        }
        parameters.phases[1 + i] = (sum * d->parameters.ph_gamma) * constants::kInverseTwoPi;
    }
    enhance_spectrum(&d->parameters, fr, amps);
    if (d->parameters.hb_s != 0)
        for (int i = 1; i <= L; i++) {
            float t = (((float)i / (float)L) - d->parameters.hb_a) / (1.0f - d->parameters.hb_a);
            if (t > 0)
                amps[i] = amps[i] * exp2f((t > 1 ? 1 : t) * d->parameters.hb_s);
        }
    for (int i = 0; i < L; i++) {
        parameters.amplitudes[1 + i] = amps[i + 1] * d->parameters.gain;
        if (frame.voiced[i])
            parameters.voicing[1 + i] = d->parameters.v_gain;
        else
            parameters.unvoiced_weights[1 + i] = uv;
    }
}

int decode_frame(DecoderState *d, const uint8_t *in, int16_t *pcm) {
    if (!d)
        return -1;
    std::int32_t fields[61];
    HarmonicFrame harmonics{};
    auto *fr = &harmonics;
    SynthesisFrame frame{};
    auto *p = &frame;
    float buf[160];
    int ret = unpack_frame(in, fields);
    if (ret < 0)
        conceal_frame(d, buf);
    else if (ret == 1) {
        frame = {};
        synthesis_frame(&d->synthesis, p, buf);
        d->comfort_noise_active = 0;
        d->has_good_frame = 0;
        d->consecutive_erasures = 0;
    } else {
        dequantize_spectrum(&d->imbe_predictor, fields, fr);
        make_synthesis_parameters(d, fr, p);
        d->consecutive_erasures = 0;
        d->comfort_noise_active = 0;
        synthesis_frame(&d->synthesis, p, buf);
        memcpy(&d->last_good_parameters, p, sizeof frame);
        d->has_good_frame = 1;
    }
    render_pcm(d, buf, pcm);
    return (uint32_t)ret >> 31;
}

} // namespace imbe::detail
