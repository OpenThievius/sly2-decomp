// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "bis.h"
#include "asega.h"
struct ACOBJ { virtual void LoadFromBrx(BufferedStream *pbis); };
extern "C" {
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
ACOBJ *PacrNew(int);
ACOBJ *PacpNew__F4ACVK(int);
void LoadAsegEventsFromBrx(void *, BufferedStream *, int, int *, void *);
void LoadOptionsFromBrx__FPvP14BufferedStream(void *, BufferedStream *);
void CAseg_LoadFromBrx(ASEG *aseg, BufferedStream *pbis) {
    ALLOCREQ request;
    int index = 0;
    aseg->tLength = pbis->ReadFloat();
    aseg->cchn = pbis->ReadS16();
    request.cb = aseg->cchn * 8;
    request.cbAlign = 0x10;
    aseg->achn = (ASEGCHN *)PvAllocSwImpl__Fi(&request);
    for (; index < aseg->cchn; index++) {
        ASEGCHN *pchn = &aseg->achn[index];
        pchn->oid = pbis->ReadS32();
        pchn->ixf = pbis->ReadS16();
        int id = pbis->ReadS8();
        if (id != -1) {
            ACOBJ *object = PacrNew(id);
            pchn->panim = (ASEGANIM *)object;
            object->LoadFromBrx(pbis);
            pchn->fAlt = 0;
        }
        id = pbis->ReadS8();
        if (id != -1) {
            ACOBJ *object = PacpNew__F4ACVK(id);
            pchn->panim = (ASEGANIM *)object;
            object->LoadFromBrx(pbis);
            pchn->fAlt = 1;
        }
        pchn->fStrip = pbis->ReadU8() != 0;
    }
    index = 0;
    int count = pbis->ReadU8();
    aseg->cpart = count;
    request.cb = count * 0xC;
    request.cbAlign = 0x10;
    aseg->apart = (ASEGPART *)AllocateZeroedFrontMemory(&request);
    for (; index < aseg->cpart; index++) {
        ASEGPART *ppart = &aseg->apart[index];
        ppart->ipart = pbis->ReadU8();
        ppart->oid = pbis->ReadS32();
        ACOBJ *object = PacpNew__F4ACVK(pbis->ReadS8());
        ppart->psink = (ASEGSINK *)object;
        object->LoadFromBrx(pbis);
    }
    LoadAsegEventsFromBrx(aseg, pbis, 0, &aseg->cevent, &aseg->aevent);
    LoadAsegEventsFromBrx(aseg, pbis, 1, &aseg->cea, &aseg->aea);
    LoadAsegEventsFromBrx(aseg, pbis, 0, &aseg->ceaRetract, &aseg->aeaRetract);
    LoadOptionsFromBrx__FPvP14BufferedStream(aseg, pbis);
}
}
