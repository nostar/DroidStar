// SPDX-License-Identifier: GPL-3.0-or-later

#include "constants.h"
#include "core.h"
#include "parameters.h"
#include "predictor_state.h"
#include "spectrum_tables.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace imbe::detail {
/* Ports of the math group: log2/exp2/sqrt approximations, FFT, Golay/FEC, the shape dequantiser,
 * IMBE helpers. */

// Interpret an exact IEEE-754 binary32 bit pattern.

static inline uint32_t f2u(float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
static inline float u2f(uint32_t u) {
    float f;
    memcpy(&f, &u, 4);
    return f;
}

/* ---------------------------------------------------------------- log2 / exp2 / sqrt */

/* log2(x) from the mantissa in [sqrt(1/2), sqrt(2)): atanh series in t=(m-1)/(m+1); x below FLT_MIN
 * (or NaN): -126 */
float log2f(float x) {
    if (!(x >= u2f(0x00800000)))
        return -126.0f;
    uint32_t bits = f2u(x);
    float m = u2f(0x3f800000 | (bits & 0x7fffff));
    float half = m * 0.5f;
    int gt = m > constants::kSqrtTwo; /* sqrt(2) */
    m = gt ? half : m;
    int e = (gt ? -126 : -127) + (int)(bits >> 23);
    float t = (m + -1.0f) / (m + 1.0f);
    float t2 = t * t;
    float p = t2 * constants::kOneNinth; /* 1/9 */
    p = p + constants::kOneSeventh;      /* 1/7 */
    p = t2 * p;
    p = p + constants::kOneFifth; /* 1/5 */
    p = t2 * p;
    p = p + constants::kOneThird; /* 1/3 */
    p = t2 * p;
    p = p + 1.0f;
    float r = t * p;
    r = r * constants::kTwoOverLnTwo; /* 2/ln 2 */
    return r + (float)e;
}

/* 2^x: x clamped to [-126, 127], integer part to the exponent, Taylor series of e^(f ln 2); NaN: 0
 */
float exp2f(float x) {
    if (x != x)
        return 0.0f;
    x = x < -126.0f ? -126.0f : x;
    x = x > 127.0f ? 127.0f : x;
    int i = (int)(x + 0.5f + 200.0f) - 200; /* round half up; x+200.5 is in [74, 327.5] */
    float f = x - (float)i;
    f = f * constants::kLnTwo;                       /* ln 2 */
    float p = f * constants::kInverseFactorialSeven; /* 1/5040 */
    p = p + constants::kInverseFactorialSix;         /* 1/720 */
    p = f * p;
    p = p + constants::kInverseFactorialFive; /* 1/120 */
    p = f * p;
    p = p + constants::kInverseFactorialFour; /* 1/24 */
    p = f * p;
    p = p + constants::kInverseFactorialThree; /* 1/6 */
    p = f * p;
    p = p + 0.5f;
    p = f * p;
    p = p + 1.0f;
    float r = f * p;
    r = r + 1.0f;
    i = i > -126 ? i : -126;
    i = i < 127 ? i : 127;
    return r * u2f(0x3f800000u + ((uint32_t)i << 23));
}

/* sqrt(x) = exp2(log2(x)/2) for x > FLT_MIN, else 0 */
float sqrtf(float x) {
    if (!(x > u2f(0x00800000)))
        return 0.0f;
    return exp2f(log2f(x) * 0.5f);
}

/* ---------------------------------------------------------------- FFT */

/* in-place complex radix-2 FFT of 512 points (re, im), forward (e^-j), unscaled; twiddles from an
 * 8192-entry cosine table, sine = cos at (k + 6144) mod 8192 */
void fft512(float *re, float *im) {
    unsigned j = 0;
    for (int i = 0; i < 512; i++) {
        if (i < (int)j) {
            float r = re[i], m = im[i];
            re[i] = re[j];
            im[i] = im[j];
            re[j] = r;
            im[j] = m;
        }
        unsigned b = 0x100;
        while (b && (j & b)) {
            j ^= b;
            b >>= 1;
        }
        j |= b;
    }
    const float *tw = spectrum_tables().cosine_cycle.data();
    for (int n = 2; n <= 512; n <<= 1) {
        int half = n >> 1;
        unsigned step = 0x2000u >> __builtin_ctz(n);
        for (int start = 0; start < 512; start += n) {
            for (int k = 0; k < half; k++) {
                float c = tw[k * step];
                float s = tw[(0x1800 + k * step) & 0x1fff];
                int q = start + k, p = start + half + k;
                float xr = re[p], xi = im[p];
                float tr = c * xr;
                tr = tr + s * xi;
                float ti = c * xi;
                ti = ti - s * xr;
                re[p] = re[q] - tr;
                im[p] = im[q] - ti;
                re[q] = tr + re[q];
                im[q] = ti + im[q];
            }
        }
    }
}

/* ---------------------------------------------------------------- IMBE helpers */

/* fundamental (cycles/sample) from the 8-bit pitch index b0 */
float fundamental_frequency(int b0) { return 2.0f / ((float)b0 + 39.5f); }

/* number of harmonics from b0: floor(0.9254 * floor((b0 + 39.5) / 4)) */
int harmonic_count(int b0) {
    int32_t w = (int32_t)((uint32_t)b0 << 1);
    int32_t t =
        (int64_t)w + 0x51 < 0 ? (int32_t)((uint32_t)w + 0x58) : (int32_t)((uint32_t)w + 0x51);
    t >>= 3;
    return (int)((float)t * constants::kHarmonicLimitScale); /* small, no saturation */
}

/* number of voicing bands from L */
int voicing_band_count(int L) { return L > 36 ? 12 : (int32_t)((uint32_t)L + 2) / 3; }

void reset_predictor(SpectrumPredictor *s) {
    auto &predictor = *s;
    predictor = {};
    predictor.harmonic_count = 30;
}

static inline int64_t f2i64_sat(float x) {
    if (x != x)
        return 0;
    if (x >= 9.22337204e18f)
        return INT64_MAX;
    if (x <= -9.22337204e18f)
        return INT64_MIN;
    return (int64_t)x;
}

// Formant enhancement weights each harmonic using spectral autocorrelation,
// clamps the gain and restores the total energy after applying the weights.
void enhance_spectrum(const DecoderParameters *kn, const HarmonicFrame *fr, float *amp) {
    const auto &parameters = *kn;
    const auto &frame = *fr;
    if (parameters.enh != 1)
        return;
    int L = frame.harmonic_count;
    if (L < 1)
        return;
    float beta = parameters.enh_beta, lo = parameters.enh_lo, hi = parameters.enh_hi;
    int every = parameters.enh_ex;
    float p_hi = parameters.enh_s, p_lo = parameters.enh_s_lo, f_split = parameters.enh_fs;
    const float *cosT = spectrum_tables().cosine_cycle.data();
    float R0 = 0.0f, R1 = 0.0f;
    for (int l = 1; l <= L; l++) {
        float a2 = amp[l] * amp[l];
        R0 = R0 + a2;
        float ph = frame.fundamental * (float)(unsigned)l;
        ph = ph * 8192.0f;
        ph = ph + 0.5f;
        R1 = R1 + a2 * cosT[f2i64_sat(ph) & 0x1fff];
    }
    if (R0 <= 0.0f)
        return;
    float R0sq = R0 * R0, R1sq = R1 * R1;
    float sum = R1sq + R0sq;
    float twoR0R1 = R1 * (R0 + R0);
    float diff = R0sq - R1sq;
    float c = constants::kSpectralEnhancementCoefficient; /* 3.01592898 */
    float w[64];
    uint32_t cnt = (uint32_t)every;
    for (int l = 1; l <= L; l++, cnt += (uint32_t)every) {
        const auto harmonic_weight = [&]() {
            float res = 1.0f;
            float den = diff * (R0 * frame.angular_frequency);
            float fl, ph, num, a;
            if (den <= 0.0f)
                return res;
            fl = (float)(unsigned)l;
            ph = frame.fundamental * fl;
            ph = ph * 8192.0f;
            ph = ph + 0.5f;
            num = sum - twoR0R1 * cosT[f2i64_sat(ph) & 0x1fff];
            num = num * c;
            if (num <= 0.0f)
                return res;
            a = amp[l];
            if (a <= 0.0f)
                return res;
            {
                float la = log2f(a);
                float lr = log2f(num / den);
                lr = lr * 0.5f;
                float W = exp2f(beta * (la + lr));
                if (every >= 1 && (int32_t)cnt <= L)
                    res = 1.0f;
                else
                    res = W > hi ? hi : (W < lo ? lo : W);
                float pw = frame.fundamental * fl < f_split ? p_lo : p_hi;
                if (pw != 1.0f)
                    res = exp2f(pw * log2f(res));
            }
            return res;
        };
        w[l] = harmonic_weight();
    }
    float E = 0.0f;
    for (int l = 1; l <= L; l++) {
        float v = amp[l] * w[l];
        amp[l] = v;
        E = E + v * v;
    }
    float g = 1.0f;
    if (E > 0.0f)
        g = sqrtf(R0 / E);
    for (int l = 1; l <= L; l++)
        amp[l] = g * amp[l];
}

/* log2 amplitudes of frame record fr (+0x50 log2 amp[L]) after formant enhancement with fixed
 * knobs, and with tilt (an increasing gain toward high harmonics) when tilt != 0: out[1..L] */

} // namespace imbe::detail
