// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <cstddef>
#include <cstdint>
namespace imbe::detail {
struct AnalysisState {
    std::int32_t window_length;
    std::int32_t half_window_length;
    const float *window;
    float window_spectrum[513];
    std::int32_t band_count;
    std::int32_t band_start[121];
    std::int16_t harmonic_bin_start[6720];
    std::int16_t harmonic_bin_count[6720];
    std::int32_t harmonic_weight_offset[6720];
    float harmonic_window_energy[6720];
    float harmonic_gain[6720];
    float window_weights[29280];
    std::int16_t silence_bin_start[14];
    std::int16_t silence_bin_count[14];
    float silence_energy[14];
};
struct HarmonicFit {
    std::int32_t harmonic_count;
    float band_ratio[8];
    float band_energy[8];
    std::uint8_t band_present[8];
    float log_amplitudes[56];
    float log_energy[56];
    float residual_energy[56];
    float harmonic_energy[56];
};
struct PitchTracker {
    std::int32_t state_count;
    std::int32_t depth;
    std::int32_t frame_count;
    float scores[120];
    std::uint8_t backpointers[600];
};
} // namespace imbe::detail
