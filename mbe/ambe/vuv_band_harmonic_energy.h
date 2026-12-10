/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef CLEAN_VUV_BAND_HARMONIC_ENERGY_H
#define CLEAN_VUV_BAND_HARMONIC_ENERGY_H

#include <stdint.h>

#define VUV_BAND_WORDS 32
#define VUV_F0_SECOND  6554

int vuv_band_harmonic_energy(const int16_t band[VUV_BAND_WORDS], int16_t f, int16_t off1, int16_t off2,
                             int16_t *m_h, int16_t *e_h, int16_t *m_e, int16_t *e_e);

int vuv_band_harmonic_energy_reads(int16_t f, int16_t off1, int16_t off2, uint8_t used[VUV_BAND_WORDS]);

#endif
