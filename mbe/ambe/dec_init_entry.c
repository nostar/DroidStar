/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_init_entry.h"

int16_t dec_init_entry(uint16_t st[DS_WORDS])
{
    return dec_state_init(st);
}
