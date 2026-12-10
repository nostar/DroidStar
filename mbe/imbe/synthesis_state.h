// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <cstddef>
#include <cstdint>
namespace imbe::detail {
struct SynthesisParameters {
    float uv_gain;
    float p_gain;
    float p_len;
    std::int32_t p_minphase;
    std::int32_t p_shift;
    float vu_fade_a;
    float vu_fade_b;
    std::int32_t noise_off;
    std::int32_t phase_init;
    std::int32_t uv_top;
    std::int32_t uv_lowcut;
    std::int32_t phase_mode;
    std::int32_t amp_log;
    std::int32_t amp_hold;
    std::int32_t amp_fmap;
    std::int32_t noise_mode;
    std::int32_t nz_kc;
    float nz_j;
    std::int32_t nz_white;
    float nz_g1;
    float nz_g2;
    std::int32_t p_hp;
    std::int32_t seed;
    float vo_a;
    float vo_b;
    float vi_a;
    float vi_b;
    float bd_a;
    float bd_b;
    std::int32_t fg_a;
    std::int32_t fg_b;
    std::int32_t ag_a;
    std::int32_t ag_b;
};
struct SynthesisFrame {
    std::int32_t active;
    float fundamental;
    std::int32_t harmonic_count;
    float amplitudes[58];
    float voicing[58];
    float unvoiced_weights[58];
    float pulse_weights[58];
    float phases[58];
    std::int32_t pulse_count;
    std::int32_t pulse_positions[2];
    float pulse_gains[2];
};
struct SynthesisState {
    SynthesisFrame previous;
    std::uint64_t harmonic_phase[58];
    std::uint64_t fundamental_phase;
    std::uint32_t noise_phase[63];
    float overlap[320];
    std::uint32_t rng;
    float window_320[320];
    float window_80[80];
    SynthesisParameters parameters;
};
} // namespace imbe::detail
