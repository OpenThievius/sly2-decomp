// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct Bis;
#include "alloc.h"
#include "murray.h"
#include "iklimb.h"
extern "C" {
struct SOPROPERTY;
extern const SOPROPERTY g_asopropertyMurray[];
void LoadStepFromBrx(MURRAY *, Bis *);
void SetSoProperties(SO *pso, int cproperty, const SOPROPERTY *aproperty);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
struct XF;
struct SO;
XF *PxfFindSo(SO *pso, int oid, int dof);
}
extern "C" void LoadMurrayFromBrx(MURRAY *murray, Bis *bis)
{
    LoadStepFromBrx(murray, bis);
    SetSoProperties((SO *)murray, 0x89, g_asopropertyMurray);
    ALLOCREQ req;
    req.cb = sizeof(IKLIMB);
    req.cbAlign = 0x10;
    murray->pikLimbA = (IKLIMB *)AllocateZeroedFrontMemory(&req);
    murray->pikLimbA->pxfUpper = (XF *)PxfFindSo(murray, 0x200, 6);
    murray->pikLimbA->pxfLower = (XF *)PxfFindSo(murray, 0x201, 6);
    murray->pikLimbA->pxfEnd = (XF *)PxfFindSo(murray, 0x202, 1);
    InitIkLimb(murray->pikLimbA);
    req.cb = sizeof(IKLIMB);
    req.cbAlign = 0x10;
    murray->pikLimbB = (IKLIMB *)AllocateZeroedFrontMemory(&req);
    murray->pikLimbB->pxfUpper = (XF *)PxfFindSo(murray, 0x203, 6);
    murray->pikLimbB->pxfLower = (XF *)PxfFindSo(murray, 0x204, 6);
    murray->pikLimbB->pxfEnd = (XF *)PxfFindSo(murray, 0x205, 1);
    InitIkLimb(murray->pikLimbB);
    murray->field_0x15F0 = murray->pikLimbA->pxfEnd;
    murray->field_0x15F4 = PxfFindSo(murray, 0x202, 6);
    murray->field_0x15F8 = murray->pikLimbB->pxfEnd;
    murray->field_0x15FC = PxfFindSo(murray, 0x205, 6);
}
