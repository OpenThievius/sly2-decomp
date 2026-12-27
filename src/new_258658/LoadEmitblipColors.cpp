// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct Bis;
#include "alloc.h"
#include "emitter.h"
#include "rgba.h"
/* the most colours a blip table keeps; the rest of a longer list is read and dropped */
static const int CRGBA_BLIP_MAX = 0x20;

extern "C" {
unsigned ReadBufferedU16(Bis *);
unsigned ReadBufferedU8(Bis *);
unsigned ReadBufferedU32(Bis *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void FilterColorRgba8_1ed278(void *);
void LoadEmitblipColors(EMITTER *emitter, Bis *bis)
{
    int count = ReadBufferedU16(bis);
    if (count) {
        EMITPARAMS *params = &emitter->pemitb->params;
        union { ALLOCREQ req; unsigned rgba; RGBA raw; } u;
        u.req.cb = count * 4 + 4;
        u.req.cbAlign = 0x10;
        int *table = (int *)PvAllocSwImpl__Fi(&u.req);
        params->table = table;
        params->colorRanges = ReadBufferedU8(bis);
        int crgba = CRGBA_BLIP_MAX;
        if (count <= CRGBA_BLIP_MAX - 1)
            crgba = count;
        *table = crgba;
        for (int index = 0; index < count; index++) {
            u.rgba = ReadBufferedU32(bis);
            FilterColorRgba8_1ed278(&u.rgba);
            if (index < *table)
                ((RGBA *)(table + 1))[index] = u.raw;
        }
    }
}
}
