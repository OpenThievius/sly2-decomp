// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct Bis;
#include "alloc.h"
struct EVT_12F590 { float t; int type; void *pv; void *pv2; };
struct EVDATA0_12F590 { int n0; int n1; int n2; int n3; float g4; float g5; float g6; };
struct EVDATA20_12F590 { int n0; int n1; float g; };
struct EVDATA17_12F590 { int n0; int n1; int n2; float g; };
extern "C" {
unsigned ReadBufferedU8(Bis *);
int ReadBufferedS8(Bis *);
int ReadBufferedS16(Bis *);
int ReadBufferedS32(Bis *);
float ReadBufferedFloat(Bis *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
int ReadBufferedRange(Bis *, void *);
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
static inline void *PvLoadEvdata0(Bis *pbis)
{
    EVDATA0_12F590 data;
    data.n0 = ReadBufferedS16(pbis);
    data.n1 = ReadBufferedS32(pbis);
    data.n2 = ReadBufferedS32(pbis);
    data.n3 = ReadBufferedS32(pbis);
    data.g6 = ReadBufferedFloat(pbis);
    data.g4 = ReadBufferedFloat(pbis);
    data.g5 = ReadBufferedFloat(pbis);
    return PvAllocSwCopy(sizeof(data), &data);
}
static inline void *PvLoadEvdata20(Bis *pbis)
{
    EVDATA20_12F590 data;
    data.n0 = ReadBufferedS32(pbis);
    data.n1 = ReadBufferedS32(pbis);
    data.g = ReadBufferedFloat(pbis);
    return PvAllocSwCopy(sizeof(data), &data);
}
extern "C" void LoadAsegEventsFromBrx(void *paseg, Bis *pbis, int fTime, int *pcevt, EVT_12F590 **paevt)
{
    int cevt = ReadBufferedU8(pbis);
    *pcevt = cevt;
    EVT_12F590 *aevt = (EVT_12F590 *)PvAllocSwClear(cevt * 0x10);
    *paevt = aevt;
    for (int ievt = 0; ievt < cevt; ievt++) {
        EVT_12F590 *pevt = &aevt[ievt];
        pevt->type = ReadBufferedS8(pbis);
        if (fTime)
            pevt->t = ReadBufferedS16(pbis) * (1.0f / 60.0f);
        switch (pevt->type) {
        case 0: {
            EVDATA0_12F590 data;
            data.n0 = ReadBufferedS16(pbis);
            data.n1 = ReadBufferedS32(pbis);
            data.n2 = ReadBufferedS32(pbis);
            data.n3 = ReadBufferedS32(pbis);
            data.g6 = ReadBufferedFloat(pbis);
            data.g4 = ReadBufferedFloat(pbis);
            data.g5 = ReadBufferedFloat(pbis);
            pevt->pv = PvAllocSwCopy(sizeof(data), &data);
            break;
        }
        case 3:
            *(float *)&pevt->pv2 = ReadBufferedS16(pbis) * (1.0f / 60.0f);
            pevt->pv = (void *)ReadBufferedS16(pbis);
            break;
        case 5:
            *(float *)&pevt->pv = ReadBufferedS16(pbis) * (1.0f / 60.0f);
            *(float *)&pevt->pv2 = ReadBufferedFloat(pbis);
            break;
        case 7:
        case 8:
            pevt->pv = (void *)ReadBufferedS32(pbis);
            *(float *)&pevt->pv2 = ReadBufferedFloat(pbis);
            break;
        case 13:
        case 14:
        case 15:
        case 16:
            pevt->pv = (void *)ReadBufferedS32(pbis);
            pevt->pv2 = (void *)ReadBufferedS32(pbis);
            break;
        case 17:
            pevt->pv = PvAllocSwClear(0x10);
            ((EVDATA17_12F590 *)pevt->pv)->n0 = ReadBufferedS32(pbis);
            ((EVDATA17_12F590 *)pevt->pv)->n1 = ReadBufferedS32(pbis);
            ((EVDATA17_12F590 *)pevt->pv)->n2 = ReadBufferedS32(pbis);
            ((EVDATA17_12F590 *)pevt->pv)->g = ReadBufferedFloat(pbis);
            break;
        case 20:
            pevt->pv = PvLoadEvdata20(pbis);
            break;
        case 1:
        case 2:
        case 21:
            pevt->pv = (void *)ReadBufferedS16(pbis);
            break;
        case 4:
        case 11:
        case 12:
        case 22:
            pevt->pv = (void *)ReadBufferedS32(pbis);
            break;
        case 24: {
            char *pb = (char *)PvAllocSw(0x18);
            ReadBufferedRange(pbis, pb);
            ReadBufferedRange(pbis, pb + 8);
            ReadBufferedRange(pbis, pb + 0x10);
            pevt->pv = pb;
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
