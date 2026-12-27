// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bis.h"
#include "alloc.h"
#include "asega.h"
struct EVDATA0 { int n0; int n1; int n2; int n3; float g4; float g5; float g6; };
struct EVDATA20 { int n0; int n1; float g; };
struct EVDATA17 { int n0; int n1; int n2; float g; };
/* the times in the file count sixtieths of a second */
static const float SECONDS_PER_TICK = 1.0f / 60.0f;

extern "C" {
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
int ReadBufferedRange(void *stream, void *destination);
}
static inline void *PvAllocSwClear(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return AllocateZeroedFrontMemory(&req);
}
static inline void *PvAllocSw(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return PvAllocSwImpl__Fi(&req);
}
static inline void *PvAllocSwCopy(int cb, void *pv)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return PvAllocSwCopyImpl__FiPv(&req, pv);
}
static inline void *PvLoadEvdata20(BufferedStream *pbis)
{
    EVDATA20 data;
    data.n0 = pbis->ReadS32();
    data.n1 = pbis->ReadS32();
    data.g = pbis->ReadFloat();
    return PvAllocSwCopy(sizeof(data), &data);
}
extern "C" void LoadAsegEventsFromBrx(ASEG *paseg, BufferedStream *pbis, int fTime, int *pcevt, ASEGEVENT **paevt)
{
    int cevt = pbis->ReadU8();
    *pcevt = cevt;
    ASEGEVENT *aevt = (ASEGEVENT *)PvAllocSwClear(cevt * sizeof(ASEGEVENT));
    *paevt = aevt;
    for (int ievt = 0; ievt < cevt; ievt++) {
        ASEGEVENT *pevt = &aevt[ievt];
        pevt->eatyp = pbis->ReadS8();
        if (fTime)
            pevt->tLocal = pbis->ReadS16() * SECONDS_PER_TICK;
        switch (pevt->eatyp) {
        case 0: {
            EVDATA0 data;
            data.n0 = pbis->ReadS16();
            data.n1 = pbis->ReadS32();
            data.n2 = pbis->ReadS32();
            data.n3 = pbis->ReadS32();
            data.g6 = pbis->ReadFloat();
            data.g4 = pbis->ReadFloat();
            data.g5 = pbis->ReadFloat();
            pevt->pv = PvAllocSwCopy(sizeof(data), &data);
            break;
        }
        case 3:
            pevt->g = pbis->ReadS16() * SECONDS_PER_TICK;
            pevt->id = pbis->ReadS16();
            break;
        case 5:
            *(float *)&pevt->pv = pbis->ReadS16() * SECONDS_PER_TICK;
            pevt->g = pbis->ReadFloat();
            break;
        case 7:
        case 8:
            pevt->id = pbis->ReadS32();
            pevt->g = pbis->ReadFloat();
            break;
        case 13:
        case 14:
        case 15:
        case 16:
            pevt->id = pbis->ReadS32();
            pevt->n = pbis->ReadS32();
            break;
        case 17:
            pevt->pv = PvAllocSwClear(sizeof(EVDATA17));
            ((EVDATA17 *)pevt->pv)->n0 = pbis->ReadS32();
            ((EVDATA17 *)pevt->pv)->n1 = pbis->ReadS32();
            ((EVDATA17 *)pevt->pv)->n2 = pbis->ReadS32();
            ((EVDATA17 *)pevt->pv)->g = pbis->ReadFloat();
            break;
        case 20:
            pevt->pv = PvLoadEvdata20(pbis);
            break;
        case 1:
        case 2:
        case 21:
            pevt->id = pbis->ReadS16();
            break;
        case 4:
        case 11:
        case 12:
        case 22:
            pevt->id = pbis->ReadS32();
            break;
        case 24: {
            LM *alm = (LM *)PvAllocSw(3 * sizeof(LM));
            ReadBufferedRange(pbis, &alm[0]);
            ReadBufferedRange(pbis, &alm[1]);
            ReadBufferedRange(pbis, &alm[2]);
            pevt->pv = alm;
            break;
        }
        case 6:
        case 9:
        case 10:
        case 18:
        case 19:
        case 23:
            break;
        }
    }
}
