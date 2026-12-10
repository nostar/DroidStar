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
 
#ifndef MBEVOCODER_H
#define MBEVOCODER_H

//#include <cinttypes>
#include <stdlib.h>
#include "imbe/imbe.h"
#include "ambe/ambe.h"
#include "ambe2/ambe2.h"

class MBEVocoder
{
public:
    MBEVocoder();
    ~MBEVocoder();
	void decode_2400x1200(int16_t *pcm, uint8_t *codec);
	void decode_2450x1150(int16_t *pcm, uint8_t *codec);
	void decode_2450(int16_t *pcm, uint8_t *codec);
    void decode_4400(int16_t *pcm, uint8_t *codec);
	void encode_2400x1200(int16_t *pcm, uint8_t *codec);
	void encode_2450x1150(int16_t *pcm, uint8_t *codec);
	void encode_2450(int16_t *pcm, uint8_t *codec);
    void encode_4400(int16_t *pcm, uint8_t *codec);
	
private:
    imbe::Decoder imbedecoder;
    imbe::Encoder imbeencoder;
    dstar_decoder *ambedecoder;
    dstar_encoder *ambeencoder;
    ambe2_decoder *ambe2decoder;
    ambe2_encoder *ambe2encoder;
};
#endif // MBEVOCODER_H
