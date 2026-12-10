/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "enc_tone_detect.h"
#include "fix_sum32_norm_log2n.h"
#include "enc_tone_detect_dtmf.h"
#include "enc_tone_detect_single.h"
#include "enc_tone_detect_pair_table.h"

#define SILENT_EXP (-13)

static int total_energy(const int32_t spec[ETD_BINS], int16_t spec_exp, int16_t *total_m, int16_t *total_exp)
{
    int16_t e = spec_exp;
    int32_t s = fix_sum32_norm_log2n(spec, ETD_BINS, &e);
    *total_m = (int16_t)(uint16_t)((uint32_t)s >> 16);
    *total_exp = e;
    return *total_m == 0 || e < SILENT_EXP;
}

int enc_tone_detect_silent(const int32_t spec[ETD_BINS], int16_t spec_exp)
{
    int16_t m, e;
    return total_energy(spec, spec_exp, &m, &e);
}

int16_t enc_tone_detect(const int32_t spec[ETD_BINS], int16_t spec_exp, int16_t level_offset,
                        int16_t state[ETD_STATE], int16_t level[2])
{
    int16_t total_m, total_exp, id = ETD_NONE;
    if (total_energy(spec, spec_exp, &total_m, &total_exp)) return ETD_NONE;
    if (enc_tone_detect_dtmf(spec, spec_exp, state[4], level_offset, total_m, total_exp, &id, level) == 1)
        return id;
    if (enc_tone_detect_single(spec, spec_exp, level_offset, total_m, total_exp, state, &id, level) == 1)
        return id;
    if (enc_tone_detect_pair_table(spec, spec_exp, level_offset, total_m, total_exp, state, &id, level))
        return id;
    return ETD_NONE;
}

int enc_tone_detect_reads_levels(const int32_t spec[ETD_BINS], int16_t spec_exp, int16_t level_offset,
                                 int16_t prev)
{
    int16_t total_m, total_exp, id, level[2], st[ETD_STATE] = { 0 }, k, lo, hi;
    if (total_energy(spec, spec_exp, &total_m, &total_exp)) return 0;
    if (enc_tone_detect_dtmf(spec, spec_exp, prev, level_offset, total_m, total_exp, &id, level) == 1) return 0;
    st[4] = prev;
    if (enc_tone_detect_single_active(prev)) {
        if (enc_tone_detect_single_smooths(prev, enc_tone_detect_single_peak(spec))) return 1;

        if (enc_tone_detect_single(spec, spec_exp, level_offset, total_m, total_exp, st, &id, level) == 1)
            return 0;
    }
    k = enc_tone_detect_pair_table_index(prev, spec);
    enc_tone_detect_pair_table_bins(k, &lo, &hi);
    return enc_tone_detect_pair_table_balanced(spec, spec_exp, lo, hi) && prev == ETDP_ID_BASE + k;
}
