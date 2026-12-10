/* SPDX-License-Identifier: GPL-3.0-or-later */

#include <string.h>
#include "enc_frame.h"
#include "enc_analyze_half.h"
#include "enc_frame_quantize.h"
#include "clean.h"

int enc_frame(struct ef_io *io, const int16_t *x, int16_t n_req, int16_t half, uint16_t cmode)
{
    struct {
        int16_t st[ENC_ST_WORDS];
    } W;
    struct efq_io Q;
    int i, rc, n = n_req > EF_N_HI ? EF_N_HI : (n_req < EF_N_LO ? EF_N_LO : n_req);
    for (i = 0; i < ENC_ST_WORDS; i++) W.st[i] = io->st_valid[i] ? (int16_t)io->st[i] : 0;
    memset(io->st_need, 0, sizeof io->st_need);
    if (half != 0 && half != 1) return EF_BAD;
    if (enc_analyze_half(W.st, x, n, half, cmode, NULL) < 0) return EF_BAD;
    if (!(half & 1)) {
        for (i = 0; i < ENC_ST_WORDS; i++) io->st[i] = (uint16_t)W.st[i];
        memset(io->st_def, 0, sizeof io->st_def);
        io->flags = 0;
        io->n = n;
        return EF_OK;
    }
    memset(&Q, 0, sizeof Q);
    for (i = 0; i < ENC_ST_WORDS; i++) Q.st[i] = (uint16_t)W.st[i];
    memcpy(Q.st_valid, io->st_valid, sizeof Q.st_valid);
    memset(Q.p0_valid, 1, sizeof Q.p0_valid);
    memset(Q.p1_valid, 1, sizeof Q.p1_valid);
    util_copy16(Q.tail, (const uint16_t *)W.st + ENC_ST_BLK_00C + EF_TAIL, EFQ_TAIL_WORDS);
    rc = enc_frame_quantize(&Q, cmode);
    if (rc == EFQ_BAD) return EF_BAD;
    if (rc == EFQ_NEED) {
        int miss = 0;
        for (i = 0; i < ENC_ST_WORDS; i++)
            if (Q.st_need[i]) io->st_need[i] = 1, miss = 1;
        return miss ? EF_NEED : EF_BAD;
    }
    memcpy(io->st, Q.st, sizeof io->st);
    memcpy(io->st_def, Q.st_def, sizeof io->st_def);
    memcpy(io->bits, Q.bits, sizeof io->bits);
    io->flags = Q.flags;
    io->n = n;
    return EF_OK;
}
