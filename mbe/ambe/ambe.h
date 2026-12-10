/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * libambe_dstar: D-STAR AMBE+ (2400 bit/s voice, 3600 bit/s with FEC) encoder
 * and decoder. Pure C99, no globals: every codec instance is its own object.
 *
 * Frame: 160 samples of 8 kHz signed 16-bit PCM <-> 72 channel bits (9 bytes,
 * bit 0 of the frame in the MSB of byte 0), as in the D-STAR voice field.
 */
#ifndef AMBE_DSTAR_H
#define AMBE_DSTAR_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DSTAR_PCM_SAMPLES 160   /* one 20 ms frame */
#define DSTAR_FRAME_BYTES 9
#define DSTAR_FRAME_BITS  72
#define DSTAR_DATA_BITS   48    /* the voice bits before the FEC */

/* Encoder mode word: bit 12 tone detection, bit 11 DTX, bit 6 noise
 * suppression. The default turns on tone detection only. */
#define DSTAR_ENC_CMODE_DEFAULT 0x1000u
#define DSTAR_ENC_CMODE_TONE    0x1000u
#define DSTAR_ENC_CMODE_DTX     0x0800u
#define DSTAR_ENC_CMODE_NS      0x0040u

/* Decoder mode word: bit 2 frame erased (repeat the last one), bit 3 frame
 * lost (mute), bit 14 tone frame. 0 for normal decoding. */
#define DSTAR_DEC_CMODE_DEFAULT 0x0000u
#define DSTAR_DEC_ERASED        0x0004u
#define DSTAR_DEC_LOST          0x0008u
#define DSTAR_DEC_TONE          0x4000u

enum dstar_status {
    DSTAR_OK = 0,
    DSTAR_ERR_ARG = -1,       /* NULL pointer or argument out of range */
    DSTAR_ERR_CONTRACT = -2,  /* the input is outside what the codec accepts; the state is
                                 unchanged. Never returned for a 9-byte frame; with soft input
                                 only for words outside 0 .. 2^softness - 1 */
    DSTAR_ERR_INTERNAL = -3   /* a library bug */
};

typedef struct dstar_encoder dstar_encoder;
typedef struct dstar_decoder dstar_decoder;

/* Caller-owned storage: allocate dstar_encoder_size() bytes (aligned for any
 * object, e.g. from malloc) and call dstar_encoder_init on it. The object
 * holds no pointers, so it may be copied with memcpy (a snapshot). */
size_t dstar_encoder_size(void);
dstar_encoder *dstar_encoder_init(void *mem);
dstar_encoder *dstar_encoder_new(void);        /* malloc + init; NULL on failure */
void dstar_encoder_free(dstar_encoder *enc);

size_t dstar_decoder_size(void);
dstar_decoder *dstar_decoder_init(void *mem);
dstar_decoder *dstar_decoder_new(void);
void dstar_decoder_free(dstar_decoder *dec);

/* Full reset, as init. The cmode is kept. */
void dstar_encoder_reset(dstar_encoder *enc);
/* Rate setup: resets only the quantiser's prediction; analysis, noise and
 * level tracking carry on. */
void dstar_encoder_ratep(dstar_encoder *enc);
void dstar_encoder_set_cmode(dstar_encoder *enc, uint16_t cmode);
uint16_t dstar_encoder_cmode(const dstar_encoder *enc);

/* 160 samples -> 9 bytes. On an error out is not written and the state is
 * unchanged. */
int dstar_encode(dstar_encoder *enc, const int16_t pcm[DSTAR_PCM_SAMPLES], uint8_t out[DSTAR_FRAME_BYTES]);
/* The same, giving the 48 voice bits (one bit per word, before the FEC) and
 * the 72 channel bits (one bit per word, frame order); either may be NULL. */
int dstar_encode_bits(dstar_encoder *enc, const int16_t pcm[DSTAR_PCM_SAMPLES],
                      uint16_t data48[DSTAR_DATA_BITS], uint16_t chan72[DSTAR_FRAME_BITS]);

/* Full reset of the decoder, as init. The cmode is kept. */
void dstar_decoder_reset(dstar_decoder *dec);
void dstar_decoder_ratep(dstar_decoder *dec);
void dstar_decoder_set_cmode(dstar_decoder *dec, uint16_t cmode);
uint16_t dstar_decoder_cmode(const dstar_decoder *dec);

/* 9 bytes -> 160 samples (hard bits). On an error pcm is not written and the
 * state is unchanged. */
int dstar_decode(dstar_decoder *dec, const uint8_t in[DSTAR_FRAME_BYTES], int16_t pcm[DSTAR_PCM_SAMPLES]);
/* Soft input.
 *
 * soft[72]: one word per channel bit, in frame order (soft[i] is the bit
 * dstar_decode takes from byte i >> 3, bit 7 - (i & 7)), before the
 * deinterleave. Each word is a confidence value 0 .. 2^softness - 1: 0 is a
 * certain 0, 2^softness - 1 a certain 1, the hard decision is the top bit.
 * Mark an erased bit with a word next to the midpoint. softness 1..14
 * (1: hard bits, as dstar_decode).
 *
 * Each Golay(24,12) word goes to a Chase-II decoder that tries the hard word
 * and flips of its 3 least reliable bits; with softness >= 2 the candidate
 * nearest the soft words wins. The 24 uncoded bits are hard-decided.
 *
 * fec_flags: DSTAR_DEC_ERASED or DSTAR_DEC_LOST: the frame is not decoded,
 * soft is not read, and the previous frame's data bits are used again. These
 * are separate from the decoder cmode bits of the same values.
 *
 * *quality (may be NULL): 0 good, 1 repeat (many corrected bits), 3 mute
 * (smoothed error rate above its threshold), 4 not decoded (fec_flags).
 * Advisory only: the decoder does not act on it. A caller that wants repeat
 * or mute sets DSTAR_DEC_ERASED or DSTAR_DEC_LOST in the decoder cmode.
 *
 * Words outside 0 .. 2^softness - 1 return DSTAR_ERR_CONTRACT when they would
 * change the result; the decoder state is then unchanged. */
int dstar_decode_soft(dstar_decoder *dec, const uint16_t soft[DSTAR_FRAME_BITS], int softness, int fec_flags,
                      int16_t pcm[DSTAR_PCM_SAMPLES], int *quality);

/* The channel decoder's figures after the last successful decode. */
struct dstar_fec_stats {
    int flags;      /* as *quality of dstar_decode_soft */
    int errors;     /* bits the Golay decoders corrected in both words */
    int errors_c1;  /* of those, in the second word (not updated for a frame not decoded) */
    int metric;     /* softness >= 2: sum of the two words' squared soft distances
                       (low 16 bits, signed; 0 for a word decoded without error);
                       softness 1: 0 */
    int rate;       /* smoothed error rate, Q15: rate = 0.99 rate + 0.01 errors / 48 */
    int threshold;  /* half the mute threshold the rate is compared with (Q15) */
};
int dstar_decoder_fec_stats(const dstar_decoder *dec, struct dstar_fec_stats *out);

const char *dstar_strerror(int status);

#ifdef __cplusplus
}
#endif

#endif
