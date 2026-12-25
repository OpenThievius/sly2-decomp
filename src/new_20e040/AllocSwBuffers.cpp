// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "zpr.h"
#include "sw.h"
#include "alloc.h"
#include "swheaps.h"
struct ACT;
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" void InitSl(void *, int);
extern "C" void InitZpr__FP3ZPR3ZPKP2LO(ZPR *, int, int);
extern "C" void func_001BE398(ROGWINDOW *, ZPR *);
extern "C" void bevy_camera_follow_activity(ACT *, int, void *);
extern "C" ACT B_002DEB30;
extern "C" void AllocSwBuffers(SW *sw)
{
    ALLOCREQ req;
    ZPR zpr;
    OBR **slot = sw->aobr;
    for (int index = 2; index >= 0; index--) {
        req.cb = 0x4800;
        req.cbAlign = 0x10;
        *slot++ = (OBR *)PvAllocSwImpl__Fi(&req);
    }
    unsigned index = 0;
    ROGWINDOW *entry = sw->arogwindow;
    req.cb = 0x8000;
    req.cbAlign = 0x10;
    sw->agrfentry = (GRFENTRY *)AllocateZeroedFrontMemory(&req);
    req.cb = 0x28;
    req.cbAlign = 0x10;
    SCOPE *pscope = (SCOPE *)AllocateZeroedFrontMemory(&req);
    sw->pscopeDefault = pscope;
    pscope->field_0x0 = -1;
    sw->pscopeDefault->field_0x8 = -1;
    InitSl(sw->pscopeDefault->sl, SCOPE_NEXT_SIBLING_OFFSET);
    InitZpr__FP3ZPR3ZPKP2LO(&zpr, 0x1400, 0x1800);
    for (; index < 2; index++) {
        func_001BE398(entry, &zpr);
        entry++;
    }
    if (sw->loadreq.grf & 0x20)
        sw->field_0x3E38 = 1;
    bevy_camera_follow_activity(&B_002DEB30, 2, 0);
}
