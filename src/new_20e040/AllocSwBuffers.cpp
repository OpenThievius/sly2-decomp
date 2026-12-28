// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "zpr.h"
#include "sw.h"
#include "alloc.h"
#include "swheaps.h"
struct ACT;
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" void InitSl(struct SL *psl, s32 ibSle);
extern "C" void InitZpr__FP3ZPR3ZPKP2LO(ZPR *, int, int);
extern "C" void InitRogWindow(ROGWINDOW *, ZPR *);
extern "C" void bevy_camera_follow_activity(void *mgr, int event, void *arg);
extern "C" ACT g_jobmgr;
extern "C" void AllocSwBuffers(SW *sw)
{
    ALLOCREQ req;
    ZPR zpr;
    for (int iaxis = 0; iaxis < 3; iaxis++) {
        req.cb = 0x4800;
        req.cbAlign = 0x10;
        sw->aobr[iaxis] = (OBR *)PvAllocSwImpl__Fi(&req);
    }
    unsigned iwindow = 0;
    ROGWINDOW *pwindow = sw->arogwindow;
    req.cb = 0x1000 * sizeof(GRFENTRY);
    req.cbAlign = 0x10;
    sw->agrfentry = (GRFENTRY *)AllocateZeroedFrontMemory(&req);
    req.cb = sizeof(SCOPE);
    req.cbAlign = 0x10;
    SCOPE *pscope = (SCOPE *)AllocateZeroedFrontMemory(&req);
    sw->pscopeDefault = pscope;
    pscope->cloneid = -1;
    sw->pscopeDefault->oid = -1;
    InitSl((struct SL *)sw->pscopeDefault->sl, SCOPE_NEXT_SIBLING_OFFSET);
    InitZpr__FP3ZPR3ZPKP2LO(&zpr, 0x1400, 0x1800);
    for (; iwindow < 2; iwindow++) {
        InitRogWindow(pwindow, &zpr);
        pwindow++;
    }
    if (sw->loadreq.grf & 0x20)
        sw->field_0x3E38 = 1;
    bevy_camera_follow_activity(&g_jobmgr, 2, 0);
}
