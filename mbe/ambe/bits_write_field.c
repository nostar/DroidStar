/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "bits_write_field.h"
#include "bits_unpack_msb.h"

void bits_write_field(uint16_t **cur, int n, uint16_t value)
{
    bits_unpack_msb(*cur, value, n);
    *cur += n;
}
