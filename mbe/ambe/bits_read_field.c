/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "bits_read_field.h"
#include "bits_pack_msb.h"

uint16_t bits_read_field(const uint16_t **cur, int n)
{
    uint16_t v = bits_pack_msb(*cur, n);
    *cur += n;
    return v;
}
