// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct Bis;
#include "alloc.h"
#include "murray.h"
#include "iklimb.h"
extern "C" {
extern char D_002C0270[];
void LoadStepFromBrx(MURRAY *, Bis *);
void SetSoProperties(MURRAY *, int, void *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
struct XF;
struct SO;
XF *func_001F4C58(SO *pso, int oid, int dof);
}
extern "C" void LoadMurrayFromBrx(MURRAY *murray, Bis *bis)
{
    LoadStepFromBrx(murray, bis);
    SetSoProperties(murray, 0x89, D_002C0270);
    ALLOCREQ req;
    req.cb = sizeof(IKLIMB);
    req.cbAlign = 0x10;
    murray->pikLimbA = (IKLIMB *)AllocateZeroedFrontMemory(&req);
    murray->pikLimbA->pxfUpper = (XF *)func_001F4C58(murray, 0x200, 6);
    murray->pikLimbA->pxfLower = (XF *)func_001F4C58(murray, 0x201, 6);
    murray->pikLimbA->pxfEnd = (XF *)func_001F4C58(murray, 0x202, 1);
    InitIkLimb(murray->pikLimbA);
    req.cb = sizeof(IKLIMB);
    req.cbAlign = 0x10;
    murray->pikLimbB = (IKLIMB *)AllocateZeroedFrontMemory(&req);
    murray->pikLimbB->pxfUpper = (XF *)func_001F4C58(murray, 0x203, 6);
    murray->pikLimbB->pxfLower = (XF *)func_001F4C58(murray, 0x204, 6);
    murray->pikLimbB->pxfEnd = (XF *)func_001F4C58(murray, 0x205, 1);
    InitIkLimb(murray->pikLimbB);
    murray->field_0x15F0 = murray->pikLimbA->pxfEnd;
    murray->field_0x15F4 = func_001F4C58(murray, 0x202, 6);
    murray->field_0x15F8 = murray->pikLimbB->pxfEnd;
    murray->field_0x15FC = func_001F4C58(murray, 0x205, 6);
}
