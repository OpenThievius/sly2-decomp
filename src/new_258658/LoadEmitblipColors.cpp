// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct Bis;
#include "alloc.h"
#include "emitter.h"
#include "rgba.h"
/* the most colours a blip table keeps; the rest of a longer list is read and dropped */
static const int CRGBA_BLIP_MAX = 0x20;

extern "C" {
u16 ReadBufferedU16(BufferedStream *stream);
int ReadBufferedU8(BufferedStream *stream);
u32 ReadBufferedU32(BufferedStream *stream);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void FilterColorRgba8_1ed278(RGBA *prgba);
void LoadEmitblipColors(EMITTER *emitter, Bis *bis)
{
    int count = ReadBufferedU16((BufferedStream *)bis);
    if (count) {
        EMITPARAMS *params = &emitter->pemitb->params;
        union { ALLOCREQ req; unsigned rgba; RGBA raw; } u;
        u.req.cb = count * 4 + 4;
        u.req.cbAlign = 0x10;
        int *table = (int *)PvAllocSwImpl__Fi(&u.req);
        params->table = table;
        params->colorRanges = ReadBufferedU8((BufferedStream *)bis);
        int crgba = CRGBA_BLIP_MAX;
        if (count <= CRGBA_BLIP_MAX - 1)
            crgba = count;
        *table = crgba;
        for (int index = 0; index < count; index++) {
            u.rgba = ReadBufferedU32((BufferedStream *)bis);
            FilterColorRgba8_1ed278((RGBA *)&u.rgba);
            if (index < *table)
                ((RGBA *)(table + 1))[index] = u.raw;
        }
    }
}
}
