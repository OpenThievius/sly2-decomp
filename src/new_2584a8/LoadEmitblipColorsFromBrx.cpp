#include "sly2.h"
struct Bis;
#include "alloc.h"
#include "emitter.h"
struct B4 { char b[4]; };
extern "C" {
unsigned ReadBufferedU16(Bis *);
unsigned ReadBufferedU8(Bis *);
unsigned ReadBufferedU32(Bis *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void FilterColorRgba8_1ed278(void *);
void LoadEmitblipColorsFromBrx(EMITTER *emitter, Bis *bis)
{
    int count = ReadBufferedU16(bis);
    if (count) {
        EMITPARAMS *blip = &emitter->pemitb->params;
        union { ALLOCREQ req; unsigned rgba; B4 raw; } u;
        u.req.cb = count * 4 + 4;
        u.req.cbAlign = 0x10;
        int *table = (int *)PvAllocSwImpl__Fi(&u.req);
        blip->table = table;
        blip->colorRanges = ReadBufferedU8(bis);
        int limit = 0x20;
        if (count <= 0x1f) limit = count;
        *table = limit;
        for (int index = 0; index < count; index++) {
            u.rgba = ReadBufferedU32(bis);
            FilterColorRgba8_1ed278(&u.rgba);
            if (index < *table) ((B4 *)(table + 1))[index] = u.raw;
        }
    }
}
}
