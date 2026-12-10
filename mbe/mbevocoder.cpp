/*
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND ISC DISCLAIMS ALL WARRANTIES WITH
 * REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
 * AND FITNESS.  IN NO EVENT SHALL ISC BE LIABLE FOR ANY SPECIAL, DIRECT,
 * INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM
 * LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE
 * OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
 * PERFORMANCE OF THIS SOFTWARE.
 */
#define _USE_MATH_DEFINES
#include <cstring>
#include <cmath>

#include "mbevocoder.h"
#include "vocoder_tables.h"

static inline uint32_t golay_24_encode(uint32_t code_word_in)
{
    static const uint32_t encoding[12] = {
        040006165,
        020003073,
        010007550,
        04003664,
        02001732,
        01006631,
        0403315,
        0201547,
        0106706,
        045227,
        024476,
        014353
    };

    uint32_t code_word_out = 0;
    for(uint16_t i = 0; i < 12; i++) {
        uint32_t temp_word = code_word_in & (1 << (11 - i));
        if(temp_word >= 1) {
            code_word_out = code_word_out ^ encoding[i];
        }
    }
    return(code_word_out);
}

static inline uint32_t golay_23_encode(uint32_t code_word_in)
{
    return golay_24_encode(code_word_in) >> 1;
}

MBEVocoder::MBEVocoder()
{
    ambedecoder = dstar_decoder_new();
    ambeencoder = dstar_encoder_new();
    ambe2decoder = ambe2_decoder_new();
    ambe2encoder = ambe2_encoder_new();
}
	
MBEVocoder::~MBEVocoder()
{
}
	
void MBEVocoder::decode_2400x1200(int16_t *pcm, uint8_t *codec)
{
    dstar_decode(ambedecoder, codec, pcm);
}

void MBEVocoder::decode_2450x1150(int16_t *pcm, uint8_t *codec)
{
    ambe2_decode_packed(ambe2decoder, codec, pcm);
}

void MBEVocoder::decode_2450(int16_t *pcm, uint8_t *codec)
{
    uint8_t ambe_data[56];

    for(int i = 0; i < 6; ++i){
        for(int j = 0; j < 8; j++){
            ambe_data[j+(8*i)] = (1 & (codec[i] >> (7 - j)));
        }
    }

    ambe_data[48] = (1 & (codec[6] >> 7));
    ambe2_decode(ambe2decoder, ambe_data, pcm);
}

void MBEVocoder::encode_2400x1200(int16_t *pcm, uint8_t *codec)
{
    dstar_encode(ambeencoder, pcm, codec);
}
	
void MBEVocoder::encode_2450x1150(int16_t *pcm, uint8_t *codec)
{
    unsigned int aOrig = 0U;
    unsigned int bOrig = 0U;
    unsigned int cOrig = 0U;
    unsigned int MASK = 0x000800U;
    uint8_t tmp[9];
		
    memset(tmp, 0, 9);
    memset(codec, 0, 9);
    encode_2450(pcm, tmp);
		
    for (unsigned int i = 0U; i < 12U; i++, MASK >>= 1) {
        unsigned int n1 = i;
        unsigned int n2 = i + 12U;
        if (READ_BIT(tmp, n1))
            aOrig |= MASK;
        if (READ_BIT(tmp, n2))
            bOrig |= MASK;
    }

    MASK = 0x1000000U;
    for (unsigned int i = 0U; i < 25U; i++, MASK >>= 1) {
        unsigned int n = i + 24U;
        if (READ_BIT(tmp, n))
            cOrig |= MASK;
    }

    unsigned int a = golay_24_encode(aOrig);

    // The PRNG
    unsigned int p = PRNG_TABLE[aOrig] >> 1;

    unsigned int b = golay_23_encode(bOrig);
    b ^= p;

    MASK = 0x800000U;
    for (unsigned int i = 0U; i < 24U; i++, MASK >>= 1) {
        unsigned int aPos = A_TABLE[i];
        WRITE_BIT(codec, aPos, a & MASK);
    }

    MASK = 0x400000U;
    for (unsigned int i = 0U; i < 23U; i++, MASK >>= 1) {
        unsigned int bPos = B_TABLE[i];
        WRITE_BIT(codec, bPos, b & MASK);
    }

    MASK = 0x1000000U;
    for (unsigned int i = 0U; i < 25U; i++, MASK >>= 1) {
        unsigned int cPos = C_TABLE[i];
        WRITE_BIT(codec, cPos, cOrig & MASK);
    }
}
	
void MBEVocoder::encode_2450(int16_t *pcm, uint8_t *codec)
{
    uint8_t ambe_bits[56];
    memset(codec, 0, 9);
    ambe2_encode(ambe2encoder, pcm, ambe_bits);

    for(int i = 0; i < 7; ++i){
        for(int j = 0; j < 8; ++j){
            codec[i] |= (ambe_bits[(i*8)+j] << (7-j));
        }
    }
}

void MBEVocoder::decode_4400(int16_t *pcm, uint8_t *codec)
{
    imbe::Frame f;
    std::copy(codec, codec+11, f.begin());
    auto decoded = imbedecoder.decode(f);
    std::copy(decoded.samples.begin(), decoded.samples.end(), pcm);
}

void MBEVocoder::encode_4400(int16_t *pcm, uint8_t *codec)
{
    imbe::Audio a;
    std::copy(pcm, pcm+160, a.begin());
    imbe::Frame f = imbeencoder.encode(a);
    std::copy(f.begin(), f.end(), codec);
}
	