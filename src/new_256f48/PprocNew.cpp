// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
extern SW B_003DD490;
/* CProc (splicenodes.h): the frame at 0x8, the formals at 0x14 and the code at 0x18 are pointers, typed so on a host too */
struct PROC {
    u8 unknown_0x0[0x8];
    struct CFrame *frame;
    u8 unknown_0xC[0x8];
    struct CPair *params;
    struct CPair *body;
};
extern "C" {
void *PvAllocSlotheapImpl(SLOTHEAP *);
void FreeSlotheapPv(SLOTHEAP *, void *);
void CGc_Collect(void *);
void *InitProcNode(void *);
extern SLOTHEAP B_00452120;
extern void *B_00452110[];
extern unsigned B_002DD2B4;
extern char g_2dd598;
PROC *PprocNew(void)
{
    if (!B_00452120.pslotFree) {
        if (!B_003DD490.fRootFrame || B_002DD2B4 >= 4) CGc_Collect(&g_2dd598);
        if (!B_00452120.pslotFree) {
            void *chunk = PvAllocSlotheapImpl(&B_00452120);
            if (B_002DD2B4) FreeSlotheapPv(&B_00452120, chunk);
            B_00452110[B_002DD2B4++] = chunk;
        }
    }
    PROC *p = (PROC *)PvAllocSlotheapImpl(&B_00452120);
    InitProcNode(p);
    p->frame = 0;
    p->params = 0;
    p->body = 0;
    return p;
}
}
