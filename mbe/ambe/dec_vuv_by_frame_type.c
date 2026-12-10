/* SPDX-License-Identifier: GPL-3.0-or-later */

#include "dec_vuv_by_frame_type.h"
#include "util_tone_id_class.h"
#include "util_fill16.h"

int dec_vuv_by_frame_type(int16_t *flags, uint16_t p[DP_WORDS], int *vuv_written)
{
    int16_t mode = (int16_t)p[DP_MODE];
    *vuv_written = 0;
    if (mode == 1) {
        int n = (int16_t)p[DP_L], step = (int16_t)p[DP_F0];
        if (n < 1 || n > 16383 || step < 0 || (int64_t)(n + 1) * 4 * step > 0x7FFFFFFFll)
            return -1;
        dec_vuv_to_harmonics(flags, p[DP_VUV + 1], (int16_t)step, n);
        return n > DEC_VUV_HARM ? n : DEC_VUV_HARM;
    }
    if (mode == 2) {
        util_fill16((uint16_t *)flags, 0, DEC_VUV_HARM);
        return DEC_VUV_HARM;
    }
    if (mode == 3) {
        int cls = util_tone_id_class((int16_t)p[DP_W1]);
        uint16_t v = p[DP_VUV + 1];
        if (cls == 0) {
            int k = (int16_t)v;
            if (k < 0 || k >= DEC_VUV_HARM) return -1;
            util_fill16((uint16_t *)flags, 0, DEC_VUV_HARM);
            flags[k] = 1;
            p[DP_VUV] = 0;
            p[DP_VUV + 1] = 1;
            *vuv_written = 1;
        } else if (cls >= 1 && cls <= 3) {
            int k1 = ((v >> 8) & 255) - 1, k2 = (v & 255) - 1;
            if (k1 < 0 || k1 >= DEC_VUV_HARM || k2 < 0 || k2 >= DEC_VUV_HARM) return -1;
            util_fill16((uint16_t *)flags, 0, DEC_VUV_HARM);
            flags[k1] = 1;
            flags[k2] = 1;
        } else
            util_fill16((uint16_t *)flags, 0, DEC_VUV_HARM);
        return DEC_VUV_HARM;
    }
    return 0;
}
