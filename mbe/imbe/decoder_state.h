// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include "parameters.h"
#include "predictor_state.h"
#include "synthesis_state.h"
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace imbe::detail {

struct HighpassCoefficients {
    float b0, b1, b2, a1, a2;
};
static_assert(sizeof(HighpassCoefficients) == 5 * sizeof(float));

// Stream history, synthesis and predictor objects own typed storage.
// The high-pass cutoff is in Hz.
struct DecoderState {
    SynthesisState synthesis;
    SynthesisFrame last_good_parameters;
    std::int32_t has_good_frame;
    std::int32_t consecutive_erasures;
    std::int32_t comfort_noise_active;
    float previous_limiter_gain;
    HighpassCoefficients highpass_coefficients;
    float highpass_history[8];
    float highpass_cutoff;
    SpectrumPredictor imbe_predictor;
    DecoderParameters parameters;
};

static_assert(std::is_standard_layout_v<DecoderState>);

} // namespace imbe::detail
