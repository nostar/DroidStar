/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "util_param_fields_xfer.h"
#include "util_copy_dir.h"
#include "tab_vq_bits.h"

#define NFIELD 7
#define FIELD0 11
#define HEAD 6
#define MID 7
#define MID_N 4
#define LAST 6

static const int16_t param_field_widths[NFIELD] = { 4, 7, 5, 4, 4, 4, 3 };

void util_param_fields_xfer(uint16_t buf[PFX_WORDS], uint16_t rec[PFX_WORDS], int to_buf)
{
    uint16_t *p = buf;
    int i, off;

    util_copy_dir(p, rec, HEAD, to_buf);
    p += HEAD;
    for (i = 0, off = FIELD0; i < NFIELD; off += tab_vq_bits[i++]) {
        util_copy_dir(p, rec + off, param_field_widths[i], to_buf);
        p += param_field_widths[i];
    }
    util_copy_dir(p, rec + MID, MID_N, to_buf);
    p += MID_N;
    for (i = 0, off = FIELD0; i < NFIELD; off += tab_vq_bits[i++]) {
        int pad = tab_vq_bits[i] - param_field_widths[i];
        util_copy_dir(p, rec + off + param_field_widths[i], pad, to_buf);
        if (pad > 0) p += pad;
    }
    util_copy_dir(p, rec + LAST, 1, to_buf);
}
