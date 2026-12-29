// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "bis.h"
#include "asega.h"
struct ACOBJ { virtual void LoadFromBrx(BufferedStream *pbis); };
extern "C" {
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void *PacrNew(int acvk);
void *PacpNew__F4ACVK(int acvk);
void LoadAsegEventsFromBrx(ASEG *, BufferedStream *, int, int *, ASEGEVENT **);
extern "C" void LoadOptionsFromBrx__FPvP14BufferedStream(BASIC *pvObject, BufferedStream *pbis);
void CAseg_LoadFromBrx(ASEG *aseg, BufferedStream *pbis) {
    ALLOCREQ request;
    int i = 0;
    aseg->tLength = pbis->ReadFloat();
    aseg->cchn = pbis->ReadS16();
    request.cb = aseg->cchn * sizeof(ASEGCHN);
    request.cbAlign = 0x10;
    aseg->achn = (ASEGCHN *)PvAllocSwImpl__Fi(&request);
    for (; i < aseg->cchn; i++) {
        ASEGCHN *pchn = &aseg->achn[i];
        pchn->oid = pbis->ReadS32();
        pchn->ixf = pbis->ReadS16();
        int kind = pbis->ReadS8();
        if (kind != -1) {
            ACOBJ *pobj = (ACOBJ *)PacrNew(kind);
            pchn->panim = (ASEGANIM *)pobj;
            pobj->LoadFromBrx(pbis);
            pchn->fAlt = 0;
        }
        kind = pbis->ReadS8();
        if (kind != -1) {
            ACOBJ *pobj = (ACOBJ *)PacpNew__F4ACVK(kind);
            pchn->panim = (ASEGANIM *)pobj;
            pobj->LoadFromBrx(pbis);
            pchn->fAlt = 1;
        }
        pchn->fStrip = pbis->ReadU8() != 0;
    }
    i = 0;
    int count = pbis->ReadU8();
    aseg->cpart = count;
    request.cb = count * sizeof(ASEGPART);
    request.cbAlign = 0x10;
    aseg->apart = (ASEGPART *)AllocateZeroedFrontMemory(&request);
    for (; i < aseg->cpart; i++) {
        ASEGPART *ppart = &aseg->apart[i];
        ppart->ipart = pbis->ReadU8();
        ppart->oid = pbis->ReadS32();
        ACOBJ *pobj = (ACOBJ *)PacpNew__F4ACVK(pbis->ReadS8());
        ppart->psink = (ASEGSINK *)pobj;
        pobj->LoadFromBrx(pbis);
    }
    LoadAsegEventsFromBrx(aseg, pbis, 0, &aseg->cevent, &aseg->aevent);
    LoadAsegEventsFromBrx(aseg, pbis, 1, &aseg->cea, &aseg->aea);
    LoadAsegEventsFromBrx(aseg, pbis, 0, &aseg->ceaRetract, &aseg->aeaRetract);
    LoadOptionsFromBrx__FPvP14BufferedStream(aseg, pbis);
}
}
