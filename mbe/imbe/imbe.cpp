// SPDX-License-Identifier: GPL-3.0-or-later

#include "core.h"
#include <cstdlib>
#include "imbe.h"
#include <new>
#include <stdexcept>

namespace imbe {
struct Encoder::State {
    detail::EncoderState *object = nullptr;
    State() {
        object = detail::create_encoder();
        if (!object)
            throw std::bad_alloc();
    }
    ~State() { detail::destroy_encoder(object); }
};
struct Decoder::State {
    detail::DecoderState *object = nullptr;
    State() {
        object = detail::create_decoder();
        if (!object)
            throw std::bad_alloc();
    }
    ~State() { detail::destroy_decoder(object); }
};
Encoder::Encoder() : state_(std::make_unique<State>()) {}
Encoder::~Encoder() = default;
Encoder::Encoder(Encoder &&) noexcept = default;
Encoder &Encoder::operator=(Encoder &&) noexcept = default;
Frame Encoder::encode(const Audio &audio) {
    if (!state_)
        throw std::logic_error("encode on moved-from encoder");
    Frame frame{};
    detail::encode_frame(state_->object, audio.data(), frame.data());
    return frame;
}
void Encoder::reset() {
    if (!state_)
        throw std::logic_error("reset on moved-from encoder");
    detail::encoder_reset(state_->object);
}
Decoder::Decoder() : state_(std::make_unique<State>()) {}
Decoder::~Decoder() = default;
Decoder::Decoder(Decoder &&) noexcept = default;
Decoder &Decoder::operator=(Decoder &&) noexcept = default;
DecodedAudio Decoder::decode(const Frame &frame) {
    if (!state_)
        throw std::logic_error("decode on moved-from decoder");
    DecodedAudio output;
    const auto pitch = static_cast<unsigned>(frame[0] & 0xfcU) |
                       static_cast<unsigned>((static_cast<unsigned>(frame[10]) >> 1U) & 3U);
    output.kind = pitch < 208            ? FrameKind::speech
                  : (pitch & ~3U) == 216 ? FrameKind::silence
                                         : FrameKind::erasure;
    detail::decode_frame(state_->object, frame.data(), output.samples.data());
    return output;
}
DecodedAudio Decoder::conceal() {
    Frame invalid{};
    invalid[0] = 0xfc;
    invalid[10] = 6;
    return decode(invalid);
}
void Decoder::reset() {
    if (!state_)
        throw std::logic_error("reset on moved-from decoder");
    detail::decoder_reset(state_->object);
}
} // namespace imbe
