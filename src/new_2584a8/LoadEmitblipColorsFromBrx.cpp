#include "sly2.h"
#include "bis.h"
#include "alloc.h"
#include "emitter.h"
#include "rgba.h"
#define MAX_BLIP_COLORS 0x20
extern "C" {
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void FilterColorRgba8_1ed278(RGBA *prgba);
/* Reads the blip's colours into a table of a count and at most MAX_BLIP_COLORS colours. */
void LoadEmitblipColorsFromBrx(EMITTER *pemitter, BufferedStream *pbis)
{
    int count = pbis->ReadU16();
    if (count) {
        EMITPARAMS *pparams = &pemitter->pemitb->params;
        union { ALLOCREQ req; unsigned rgba; RGBA color; } u;
        u.req.cb = count * sizeof(RGBA) + sizeof(int);
        u.req.cbAlign = 0x10;
        int *table = (int *)PvAllocSwImpl__Fi(&u.req);
        pparams->table = table;
        pparams->colorRanges = pbis->ReadU8();
        int limit = MAX_BLIP_COLORS;
        if (count < MAX_BLIP_COLORS)
            limit = count;
        *table = limit;
        for (int index = 0; index < count; index++) {
            u.rgba = pbis->ReadU32();
            FilterColorRgba8_1ed278(&u.color);
            if (index < *table)
                ((RGBA *)(table + 1))[index] = u.color;
        }
    }
}
}
