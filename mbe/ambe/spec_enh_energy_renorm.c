/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "spec_enh_energy_renorm.h"
#include "fix_block_normalize16.h"
#include "fix_dot_norm.h"
#include "fix_div_norm.h"
#include "fix_sqrt_norm.h"
#include "fix_mult_array.h"
#include "fix_shl_array_sat.h"

int16_t spec_enh_energy_renorm(int16_t *m, int n, int16_t *m_exp, int16_t rm0, int16_t rm0_exp)
{
    int16_t e, e_energy, eq, energy_hi, q, gamma;
    int32_t energy;
    int64_t root;

    (void)fix_block_normalize16(m, m, n, m_exp);
    energy = fix_dot_norm(m, m, n, &e);
    e_energy = (int16_t)(uint16_t)((uint32_t)(uint16_t)e + 2u * (uint16_t)*m_exp);
    energy_hi = (int16_t)(uint16_t)((uint32_t)energy >> 16);
    if (energy_hi == 0) return 0;

    q = fix_div_norm((int32_t)((uint32_t)(uint16_t)rm0 << 16), energy_hi, rm0_exp, e_energy, &eq);
    root = fix_sqrt_norm((int32_t)((uint32_t)(uint16_t)q << 16), &eq);
    gamma = (int16_t)(uint16_t)(((uint64_t)root >> 16) & 0xFFFFu);
    fix_mult_array(m, m, n, gamma);

    *m_exp = (int16_t)(uint16_t)((uint16_t)*m_exp + (uint16_t)eq);
    if (*m_exp > 0) {
        int16_t sh = *m_exp;
        if (sh > 31) return sh;
        fix_shl_array_sat(m, m, n, sh);
        *m_exp = 0;
        return sh;
    }
    return 0;
}
