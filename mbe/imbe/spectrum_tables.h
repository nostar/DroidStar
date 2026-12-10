// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <array>
#include <cstdint>

namespace imbe::detail {

inline constexpr int kMinimumHarmonics = 9;
inline constexpr int kMaximumHarmonics = 56;
inline constexpr int kHarmonicTableRows = kMaximumHarmonics - kMinimumHarmonics + 1;

// Each row corresponds to harmonic_count - kMinimumHarmonics. The 79 wire
// entries are (field index, bit index) pairs. Quantizer steps are five pairs
// of (bit width, step size); allocations cover the 50 residual coefficients.
// DCT matrices use an 18-column stride and a 324-element slot per transform size.
struct SpectrumTables {
    std::array<std::array<std::int32_t, 158>, kHarmonicTableRows> wire_bit_map{};
    std::array<std::array<float, 10>, kHarmonicTableRows> quantizer_steps{};
    std::array<std::array<std::int32_t, 6>, kHarmonicTableRows> band_sizes{};
    std::array<std::array<std::int32_t, 50>, kHarmonicTableRows> residual_bit_allocations{};
    std::array<float, 18 * 324> cosine_transforms{};
    std::array<float, 64> gain_levels{};
    std::array<float, 11> residual_steps{};
    std::array<float, 9> residual_weights{};
    std::array<float, 43> phase_weights{};
    std::array<float, 8192> cosine_cycle{};
    std::array<float, 64> inverse_harmonic_counts{};
    std::array<float, 64> harmonic_gain_bias{};
};

// Immutable typed values, initialized once on first use.
const SpectrumTables &spectrum_tables();

} // namespace imbe::detail
