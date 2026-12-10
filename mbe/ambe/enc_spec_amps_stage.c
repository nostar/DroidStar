/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_spec_amps_stage.h"
#include "clean.h"

void enc_spec_amps_stage(uint16_t p[DP_WORDS], int16_t j, const uint16_t *sil, const int32_t spec[SFLA_BINS],
                         int16_t e0, int16_t off, int16_t *level, const struct esas_ns *ns)
{
    int16_t f0 = (int16_t)p[DP_F0], n = (int16_t)p[DP_L];
    uint32_t vuv = ((uint32_t)p[DP_VUV] << 16) | p[DP_VUV + 1];
    if (j == 0) {
        if ((int16_t)p[DP_MODE] == 2)
            util_copy16(&p[DP_AMP], sil + 1, n);
        else
            spec_frame_log_amps((int16_t *)&p[DP_AMP], spec, e0, f0, n, off, vuv, level);
    }
    if (ns)
        enc_noise_suppress(ns->st, j, ns->lvl[0], ns->lvl[1], ns->lvl[2], ns->mask, j, vuv, j == 0,
                           (int16_t *)&p[DP_AMP], f0, n);
}
