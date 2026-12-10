// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>

namespace imbe {
inline constexpr std::size_t samples_per_frame = 160;
inline constexpr std::size_t bytes_per_frame = 11;
inline constexpr unsigned sample_rate = 8000;
inline constexpr unsigned encoder_delay_frames = 2;
using Audio = std::array<std::int16_t, samples_per_frame>;
using Frame = std::array<std::uint8_t, bytes_per_frame>;

enum class FrameKind : std::uint8_t { speech, silence, erasure };
struct DecodedAudio {
    Audio samples{};
    FrameKind kind = FrameKind::speech;
};

// One instance per stream. Separate instances may run concurrently.
// Moving transfers state; reset(), encode() and decode() on a moved-from
// instance throw std::logic_error. Construction may throw std::bad_alloc.
class Encoder {
  public:
    Encoder();
    ~Encoder();
    Encoder(Encoder &&) noexcept;
    Encoder &operator=(Encoder &&) noexcept;
    Encoder(const Encoder &) = delete;
    Encoder &operator=(const Encoder &) = delete;
    [[nodiscard]] Frame encode(const Audio &audio);
    void reset();

  private:
    struct State;
    std::unique_ptr<State> state_;
};

class Decoder {
  public:
    Decoder();
    ~Decoder();
    Decoder(Decoder &&) noexcept;
    Decoder &operator=(Decoder &&) noexcept;
    Decoder(const Decoder &) = delete;
    Decoder &operator=(const Decoder &) = delete;
    [[nodiscard]] DecodedAudio decode(const Frame &frame);
    // Conceal a missing payload with the same policy as an invalid frame.
    [[nodiscard]] DecodedAudio conceal();
    void reset();

  private:
    struct State;
    std::unique_ptr<State> state_;
};
} // namespace imbe
