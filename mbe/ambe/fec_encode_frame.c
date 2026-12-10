/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "fec_encode_frame.h"
#include "bits_pack_msb.h"
#include "bits_unpack_msb32.h"
#include "fec_golay_encode.h"
#include "fec_pn_descramble.h"
#include "clean.h"

#define GOLAY_DATA_BITS 12
#define GOLAY_CODE_BITS 24

static const int16_t golay_gen[GOLAY_DATA_BITS] = {
    0x0a4f, 0x0f68, 0x07b4, 0x03da, 0x01ed, 0x0ab9,
    0x0f13, 0x0dc6, 0x06e3, 0x093e, 0x049f, 0x0c75
};

void fec_encode_frame(const uint16_t in[FEC_FRAME_IN_WORDS], uint16_t out[FEC_FRAME_OUT_WORDS])
{
    uint16_t seed = 0;
    int b;
    for (b = 0; b < 2; b++) {
        uint16_t data = bits_pack_msb(in + GOLAY_DATA_BITS * b, GOLAY_DATA_BITS);
        int64_t cw;
        if (b == 0) seed = data;
        cw = fec_golay_encode(golay_gen, GOLAY_DATA_BITS, (int16_t)data, GOLAY_DATA_BITS);
        bits_unpack_msb32(out + GOLAY_CODE_BITS * b, (uint32_t)((uint64_t)cw & 0xFFFFFFFFu), GOLAY_CODE_BITS);
    }
    fec_pn_descramble((int16_t *)(out + GOLAY_CODE_BITS), GOLAY_CODE_BITS, seed, 1);
    util_copy16(out + 2 * GOLAY_CODE_BITS, in + 2 * GOLAY_DATA_BITS,
                FEC_FRAME_IN_WORDS - 2 * GOLAY_DATA_BITS);
}
