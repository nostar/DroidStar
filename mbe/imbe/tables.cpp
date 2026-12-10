// SPDX-License-Identifier: GPL-3.0-or-later

#include "native_tables.h"
#include "spectrum_tables.h"
#include <algorithm>
namespace imbe::detail {
const SpectrumTables &spectrum_tables() {
    static const SpectrumTables result = [] {
        SpectrumTables value;
        for (std::size_t row = 0; row < value.wire_bit_map.size(); ++row)
            std::copy_n(tables::spectrum_wire_bit_map + row * value.wire_bit_map[row].size(),
                        value.wire_bit_map[row].size(), value.wire_bit_map[row].begin());
        for (std::size_t row = 0; row < value.quantizer_steps.size(); ++row)
            std::copy_n(tables::spectrum_quantizer_steps + row * value.quantizer_steps[row].size(),
                        value.quantizer_steps[row].size(), value.quantizer_steps[row].begin());
        for (std::size_t row = 0; row < value.band_sizes.size(); ++row)
            std::copy_n(tables::spectrum_band_sizes + row * value.band_sizes[row].size(),
                        value.band_sizes[row].size(), value.band_sizes[row].begin());
        for (std::size_t row = 0; row < value.residual_bit_allocations.size(); ++row)
            std::copy_n(tables::spectrum_residual_bit_allocations +
                            row * value.residual_bit_allocations[row].size(),
                        value.residual_bit_allocations[row].size(),
                        value.residual_bit_allocations[row].begin());
        std::copy_n(tables::spectrum_cosine_transforms, value.cosine_transforms.size(),
                    value.cosine_transforms.begin());
        std::copy_n(tables::spectrum_gain_levels, value.gain_levels.size(),
                    value.gain_levels.begin());
        std::copy_n(tables::spectrum_residual_steps, value.residual_steps.size(),
                    value.residual_steps.begin());
        std::copy_n(tables::spectrum_residual_weights, value.residual_weights.size(),
                    value.residual_weights.begin());
        std::copy_n(tables::spectrum_phase_weights, value.phase_weights.size(),
                    value.phase_weights.begin());
        std::copy_n(tables::spectrum_cosine_cycle, value.cosine_cycle.size(),
                    value.cosine_cycle.begin());
        std::copy_n(tables::spectrum_inverse_harmonic_counts, value.inverse_harmonic_counts.size(),
                    value.inverse_harmonic_counts.begin());
        std::copy_n(tables::spectrum_harmonic_gain_bias, value.harmonic_gain_bias.size(),
                    value.harmonic_gain_bias.begin());
        return value;
    }();
    return result;
}
} // namespace imbe::detail
