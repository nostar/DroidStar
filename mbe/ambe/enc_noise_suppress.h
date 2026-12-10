/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef CLEAN_ENC_NOISE_SUPPRESS_H
#define CLEAN_ENC_NOISE_SUPPRESS_H
#include <stdint.h>

enum enc_ns_word {
    ENS_GAIN = 0,
    ENS_SPEC = 1,
    ENS_SPEC_EXP = 0x21,
    ENS_HIST1 = 34,
    ENS_HIST2 = 66,
    ENS_NOISE = 98,
    ENS_NOISE_EXP = 0xC2,
    ENS_WORDS = 0xC5
};
#define ENS_GAINS 33

int enc_noise_suppress_reads_a1(int16_t j, int16_t t1, uint16_t mask);

int enc_noise_suppress_log_range(int16_t w, int16_t count, int *lo, int *hi);

void enc_noise_suppress(int16_t st[ENS_WORDS], int16_t j, int16_t a1, int16_t a2, int16_t a3, uint16_t mask,
                        int16_t t1, uint32_t cmode, int do_log, int16_t *logs, int16_t w, int16_t count);
#endif
