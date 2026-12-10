// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include "analysis_state.h"
#include "parameters.h"
#include "predictor_state.h"
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace imbe::detail {

struct AnalysisFrame {
    float long_real[257];
    float long_imaginary[257];
    float short_real[257];
    float short_imaginary[257];
    float energy;
    float peak_ratio;
    std::int32_t low_frequency;
    float harmonic_fit[120];
};
static_assert(sizeof(AnalysisFrame) == 0x11fc);
struct NetworkFrame {
    float harmonic_fit[120];
    float yin[120];
    float band_energy[64];
    float energy;
};
static_assert(sizeof(NetworkFrame) == 305 * sizeof(float));
struct InputFilter {
    float b0, b1, b2, a1, a2;
    float x1, x2, y1, y2;
    float cutoff;
};
// Frequencies are cycles/sample; logarithmic frequencies are base two.
struct EncoderState {
    std::int32_t imbe_pitch_codes[120];
    SpectrumQuantizer spectrum_quantizer;
    EncoderParameters parameters;
    std::int32_t parameters_dirty;
    float pitch_frequency[120];
    float inverse_pitch_frequency[120];
    float relative_log_pitch[120];
    float log_pitch_frequency[120];
    std::int32_t harmonic_counts[120];
    float transition_costs[120 * 120];
    AnalysisState analysis_256;
    AnalysisState analysis_160;
    float pcm_history[1024];
    std::int64_t frame_count;
    AnalysisFrame analysis_history[3];
    PitchTracker pitch_tracker;
    float noise_floor;
    std::int32_t gate_hang;
    InputFilter input_filter;
    NetworkFrame network_history[6];
    float network_input[6 * 305];
    float network_output[121];
    float pitch_costs[3 * 120];
};
static_assert(std::is_standard_layout_v<EncoderState>);

} // namespace imbe::detail
