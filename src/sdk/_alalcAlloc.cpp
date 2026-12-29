/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "mpeg.h"
extern "C" {
void _Error(MPEGDEC *, const char *);
s32 _alalcAlloc(MPEGDEC *decoder, MPEGWORKAREA *area, s32 size, u32 alignment) {
    s32 start = ((area->used + alignment - 1) / alignment) * alignment;
    u32 end = start + size;
    if (area->base + area->size < end) {
        _Error(decoder, "work area size is too small");
        return 0;
    }
    area->used = end;
    return start;
}
}
