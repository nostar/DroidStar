// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <cstdint>
#include <cstring>
#include <limits>

namespace imbe::detail {
struct EncoderState;
struct DecoderState;
struct AnalysisState;
struct HarmonicFit;
struct PitchTracker;
struct SpectrumPredictor;
struct HarmonicFrame;
struct EncoderParameters;
struct DecoderParameters;
struct SynthesisParameters;
struct SynthesisState;
struct SynthesisFrame;
static_assert(sizeof(void *) == 8 && sizeof(float) == 4 && sizeof(double) == 8);
static_assert(std::numeric_limits<float>::is_iec559);
float log2f(float x);
float exp2f(float x);
float sqrtf(float x);
void fft512(float *re, float *im);
void analysis_spectrum(const AnalysisState *win, const float *x, int center, float *re, float *im);
void analysis_harmfit(const AnalysisState *an, const float *re, const float *im, float *out,
                      float *energy);
void analysis_yin(const float *x, int center, const float *lags, int nlags, int maxlag, float *out);
float analysis_fit_free(const AnalysisState *an, const float *re, const float *im, int nharm,
                        HarmonicFit *res, float f0);
void viterbi_reset(PitchTracker *v, int nstates, int depth);
void viterbi_push(PitchTracker *v, const float *cost, const float *trans);
int viterbi_decide(const PitchTracker *v, int lag);
void pitch_network_forward(const float *in, float *out);
void hwin_init(AnalysisState *an, const float *win, int wlen, const float *f0s, const int *nh,
               int nbands);
DecoderState *create_decoder();
void decoder_defaults(DecoderParameters *knobs);
void decoder_reset(DecoderState *d);
void destroy_decoder(DecoderState *d);
void conceal_frame(DecoderState *d, float *buf160);
void render_pcm(DecoderState *d, float *buf160, int16_t *pcm160);
void enhance_spectrum(const DecoderParameters *knobs, const HarmonicFrame *dqout, float *amps);
void reset_predictor(SpectrumPredictor *st);
void synthesis_defaults(SynthesisParameters *knobs);
void synthesis_init(SynthesisState *st);
void synthesis_frame(SynthesisState *st, const SynthesisFrame *params, float *out160);
void synthesis_comfort(SynthesisState *st, float *out160, float rms);
void synthesis_amplitudes(SynthesisState *s, const SynthesisFrame *frame, float *amp65,
                          float *band65);
void inverse_noise_transform(float *re, float *im);
void harmonic_weights(const SynthesisFrame *frame, const float *weight, int lowcut, float *out257,
                      float top);
void inverse_pulse_transform(float *re, float *im);
void pack_frame(const std::int32_t *fields, uint8_t *frame11);
int unpack_frame(const uint8_t *frame11, std::int32_t *fields);
void predict_spectrum(const SpectrumPredictor *st, int L, float *out);
void dequantize_spectrum(SpectrumPredictor *st, const std::int32_t *fields, HarmonicFrame *out);
void quantize_spectrum(SpectrumPredictor *st, int b0, const uint8_t *v, const float *amps,
                       std::int32_t *out, float g);
int encode_frame(EncoderState *e, const int16_t *pcm160, uint8_t *frame11);
int decode_frame(DecoderState *d, const uint8_t *frame11, int16_t *pcm160);
void make_synthesis_parameters(DecoderState *d, const HarmonicFrame *fr, SynthesisFrame *params);
float fundamental_frequency(int b0);
int harmonic_count(int b0);
int voicing_band_count(int L);
EncoderState *create_encoder();
void encoder_reset(EncoderState *e);
void destroy_encoder(EncoderState *e);
void analyze_frame(EncoderState *e, const int16_t *pcm160);
int speech_gate(EncoderState *e, float level);
void harmonic_thresholds(const EncoderState *e, const HarmonicFit *a, const uint8_t *flags, int n,
                         float *out, float f0);
void encoder_knobs_default(EncoderParameters *k);

} // namespace imbe::detail
