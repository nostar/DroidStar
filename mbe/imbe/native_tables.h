// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <cstdint>
namespace imbe::detail::tables {
extern const float pitch_input_mean[305];
extern const float pitch_input_inverse_stddev[305];
extern const int8_t pitch_layer_one_weights[292800];
extern const float pitch_layer_one_bias[160];
extern const float pitch_layer_one_scale[160];
extern const int8_t pitch_layer_two_weights[15360];
extern const float pitch_layer_two_bias[96];
extern const float pitch_layer_two_scale[96];
extern const int8_t pitch_output_weights[11616];
extern const float pitch_output_bias[121];
extern const float pitch_output_scale[121];
extern const float pitch_frequencies[120];
extern const float pitch_harmonic_counts[120];
extern const float analysis_window_256[256];
extern const float analysis_window_160[160];
extern const int32_t voicing_band_boundaries[10];
extern const float voicing_intercepts[72];
extern const float voicing_slopes[72];
extern const float highpass_design[2];
extern const int32_t spectrum_wire_bit_map[7584];
extern const float spectrum_quantizer_steps[480];
extern const int32_t spectrum_band_sizes[288];
extern const int32_t spectrum_residual_bit_allocations[2400];
extern const float spectrum_cosine_transforms[5832];
extern const float spectrum_gain_levels[64];
extern const float spectrum_residual_steps[11];
extern const float spectrum_residual_weights[9];
extern const float spectrum_phase_weights[43];
extern const float spectrum_cosine_cycle[8192];
extern const float spectrum_inverse_harmonic_counts[64];
extern const float spectrum_harmonic_gain_bias[64];
} // namespace imbe::detail::tables
