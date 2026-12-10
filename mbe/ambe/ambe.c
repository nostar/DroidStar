/* SPDX-License-Identifier: GPL-3.0-or-later */

#include <stdlib.h>
#include <string.h>

#include "ambe.h"
#include "clean.h"
#include "fec_init.h"
#include "enc_init_entry.h"
#include "dec_init_entry.h"
#include "enc_frame.h"
#include "dec_frame.h"
#include "fec_frame_encode_entry.h"
#include "dstar_golay_dec.h"
#include "quant_params_init.h"
#include "util_gate_params_copy.h"

#define HALF 80

#define DEC_GATE      0x308
#define DEC_GATE_N    9
#define ENC_GATE_SRC  (ENC_ST_BLK_00C + 0x308)

struct dstar_encoder {
    uint16_t cmode;
    uint16_t fec[FEC_ST_WORDS];
    struct ef_io io;
    uint16_t snap[ENC_ST_WORDS];
};

struct dstar_decoder {
    uint16_t cmode;
    uint16_t fec[FEC_ST_WORDS];
    uint16_t st[DS_WORDS];
    uint16_t chan[DFU_FRAME_WORDS];
    uint16_t loc[DP_WORDS];
    struct df_masks m;
    struct {
        uint16_t fec[FEC_ST_WORDS], st[DS_WORDS], chan[DFU_FRAME_WORDS], loc[DP_WORDS];
    } snap;
};

size_t dstar_encoder_size(void) { return sizeof(struct dstar_encoder); }

void dstar_encoder_reset(dstar_encoder *enc)
{
    if (!enc) return;
    enc_init_entry(enc->io.st);
    fec_init(enc->fec);
    memset(enc->io.st_valid, 1, sizeof enc->io.st_valid);
}

dstar_encoder *dstar_encoder_init(void *mem)
{
    dstar_encoder *enc = mem;
    if (!enc) return NULL;
    memset(enc, 0, sizeof *enc);
    enc->cmode = DSTAR_ENC_CMODE_DEFAULT;
    dstar_encoder_reset(enc);
    return enc;
}

dstar_encoder *dstar_encoder_new(void)
{
    void *p = malloc(sizeof(struct dstar_encoder));
    return p ? dstar_encoder_init(p) : NULL;
}

void dstar_encoder_free(dstar_encoder *enc) { free(enc); }

void dstar_encoder_ratep(dstar_encoder *enc)
{
    if (enc) quant_params_init(enc->io.st + ENC_ST_QP);
}

void dstar_encoder_set_cmode(dstar_encoder *enc, uint16_t cmode)
{
    if (enc) enc->cmode = cmode;
}

uint16_t dstar_encoder_cmode(const dstar_encoder *enc) { return enc ? enc->cmode : 0; }

static int ef_status(int rc)
{
    return rc == EF_OK ? DSTAR_OK : rc == EF_NEED ? DSTAR_ERR_INTERNAL : DSTAR_ERR_CONTRACT;
}

int dstar_encode_bits(dstar_encoder *enc, const int16_t pcm[DSTAR_PCM_SAMPLES],
                      uint16_t data48[DSTAR_DATA_BITS], uint16_t chan72[DSTAR_FRAME_BITS])
{
    uint16_t chan[FEC_FRAME_OUT_WORDS];
    int rc, half;

    if (!enc || !pcm) return DSTAR_ERR_ARG;
    memcpy(enc->snap, enc->io.st, sizeof enc->snap);
    for (half = 0; half < 2; half++) {
        rc = ef_status(enc_frame(&enc->io, pcm + HALF * half, HALF, (int16_t)half, enc->cmode));
        if (rc != DSTAR_OK) {
            memcpy(enc->io.st, enc->snap, sizeof enc->snap);
            return rc;
        }
    }
    fec_frame_encode_entry(enc->io.bits, chan);
    if (data48) memcpy(data48, enc->io.bits, DSTAR_DATA_BITS * sizeof *data48);
    if (chan72) memcpy(chan72, chan, sizeof chan);
    return DSTAR_OK;
}

int dstar_encode(dstar_encoder *enc, const int16_t pcm[DSTAR_PCM_SAMPLES], uint8_t out[DSTAR_FRAME_BYTES])
{
    uint16_t chan[DSTAR_FRAME_BITS];
    int i, rc;

    if (!out) return DSTAR_ERR_ARG;
    rc = dstar_encode_bits(enc, pcm, NULL, chan);
    if (rc != DSTAR_OK) return rc;
    memset(out, 0, DSTAR_FRAME_BYTES);
    for (i = 0; i < DSTAR_FRAME_BITS; i++)
        out[i >> 3] |= (uint8_t)((chan[i] & 1u) << (7 - (i & 7)));
    return DSTAR_OK;
}

size_t dstar_decoder_size(void) { return sizeof(struct dstar_decoder); }

void dstar_decoder_reset(dstar_decoder *dec)
{
    uint16_t e[ENC_ST_WORDS];

    if (!dec) return;
    dec_init_entry(dec->st);
    fec_init(dec->fec);
    enc_init_entry(e);
    util_gate_params_copy(dec->st + DEC_GATE, e + ENC_GATE_SRC);
}

dstar_decoder *dstar_decoder_init(void *mem)
{
    dstar_decoder *dec = mem;
    if (!dec) return NULL;
    memset(dec, 0, sizeof *dec);
    dec->cmode = DSTAR_DEC_CMODE_DEFAULT;
    dstar_decoder_reset(dec);
    return dec;
}

dstar_decoder *dstar_decoder_new(void)
{
    void *p = malloc(sizeof(struct dstar_decoder));
    return p ? dstar_decoder_init(p) : NULL;
}

void dstar_decoder_free(dstar_decoder *dec) { free(dec); }

void dstar_decoder_ratep(dstar_decoder *dec)
{
    if (dec) quant_params_init(dec->st + DS_QPARAMS);
}

void dstar_decoder_set_cmode(dstar_decoder *dec, uint16_t cmode)
{
    if (dec) dec->cmode = cmode;
}

uint16_t dstar_decoder_cmode(const dstar_decoder *dec) { return dec ? dec->cmode : 0; }

static void dec_save(dstar_decoder *dec)
{
    memcpy(dec->snap.fec, dec->fec, sizeof dec->fec);
    memcpy(dec->snap.st, dec->st, sizeof dec->st);
    memcpy(dec->snap.chan, dec->chan, sizeof dec->chan);
    memcpy(dec->snap.loc, dec->loc, sizeof dec->loc);
}

static int dec_restore(dstar_decoder *dec, int rc)
{
    memcpy(dec->fec, dec->snap.fec, sizeof dec->fec);
    memcpy(dec->st, dec->snap.st, sizeof dec->st);
    memcpy(dec->chan, dec->snap.chan, sizeof dec->chan);
    memcpy(dec->loc, dec->snap.loc, sizeof dec->loc);
    return rc;
}

int dstar_decode_soft(dstar_decoder *dec, const uint16_t soft[DSTAR_FRAME_BITS], int softness, int fec_flags,
                      int16_t pcm[DSTAR_PCM_SAMPLES], int *quality)
{
    int16_t out[DSTAR_PCM_SAMPLES], code;
    uint16_t in[FEC_DEC_SOFT], data[FEC_DEC_BITS];
    int q, half, n, rc;

    if (!dec || !soft || !pcm || softness < 1 || softness > 14) return DSTAR_ERR_ARG;
    dec_save(dec);
    memcpy(in, soft, sizeof in);
    q = dstar_golay_dec(softness, fec_flags, data, in, dec->fec);
    if (q < 0) return dec_restore(dec, DSTAR_ERR_CONTRACT);

    if (!(fec_flags & FEC_DSTAR_LOST_MASK)) memcpy(dec->chan, data, sizeof data);

    memset(dec->m.svalid, 1, sizeof dec->m.svalid);
    memset(dec->m.lvalid, 1, sizeof dec->m.lvalid);
    dec->m.fvalid = 1;
    for (half = 0; half < 2; half++) {
        rc = dec_frame(out + HALF * half, &n, HALF, (int16_t)dec->cmode, (int16_t)half, dec->st, dec->chan,
                       dec->loc, &code, &dec->m);
        if (rc != DF_OK) return dec_restore(dec, rc == DF_NEED ? DSTAR_ERR_INTERNAL : DSTAR_ERR_CONTRACT);
        if (n != HALF) return dec_restore(dec, DSTAR_ERR_INTERNAL);
    }
    memcpy(pcm, out, sizeof out);
    if (quality) *quality = q;
    return DSTAR_OK;
}

int dstar_decoder_fec_stats(const dstar_decoder *dec, struct dstar_fec_stats *out)
{
    if (!dec || !out) return DSTAR_ERR_ARG;
    out->flags = dec->fec[FEC_ST_FLAGS];
    out->errors = (int16_t)dec->fec[FEC_ST_TOTAL];
    out->errors_c1 = (int16_t)dec->fec[FEC_ST_NFLIP1];
    out->metric = (int16_t)dec->fec[FEC_ST_ERR0];
    out->rate = (int16_t)dec->fec[FEC_ST_RATE];
    out->threshold = (int16_t)dec->fec[FEC_ST_THRESH];
    return DSTAR_OK;
}

int dstar_decode(dstar_decoder *dec, const uint8_t in[DSTAR_FRAME_BYTES], int16_t pcm[DSTAR_PCM_SAMPLES])
{
    uint16_t bits[DSTAR_FRAME_BITS];
    int i;

    if (!in) return DSTAR_ERR_ARG;
    for (i = 0; i < DSTAR_FRAME_BITS; i++) bits[i] = (uint16_t)((in[i >> 3] >> (7 - (i & 7))) & 1u);
    return dstar_decode_soft(dec, bits, 1, 0, pcm, NULL);
}

const char *dstar_strerror(int status)
{
    switch (status) {
    case DSTAR_OK: return "ok";
    case DSTAR_ERR_ARG: return "bad argument";
    case DSTAR_ERR_CONTRACT: return "input outside the codec's checked contract";
    case DSTAR_ERR_INTERNAL: return "internal error (missing state word)";
    default: return "unknown status";
    }
}
