// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <cstdint>
namespace imbe::detail {
// Index zero is the predictor boundary value; harmonics occupy indices 1..L.
struct HarmonicFrame {
    float fundamental;
    float angular_frequency;
    std::int32_t harmonic_count;
    std::uint8_t voiced[56];
    float log_amplitudes[56];
};
struct SpectrumPredictor {
    std::int32_t harmonic_count;
    float log_amplitudes[58];
};
struct SpectrumQuantizer {
    SpectrumPredictor predictor;
    std::int32_t fields[61];
};
static_assert(sizeof(SpectrumPredictor) == 0xec);
static_assert(sizeof(SpectrumQuantizer) == 480);
} // namespace imbe::detail
