// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
#include "sw.h"
typedef GCNODE<PROC_SIZE> PROCNODE;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
extern PROCNODE *B_002DD2B0;
extern PROCNODE *B_002DD2B8;
extern PROCNODE *B_00452110[];
extern SLOTHEAP B_00452120;
extern unsigned g_2dd598[];
void UnlinkProcNode(PROCNODE *);
}

static inline PROCNODE *ProcNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452110[pool] + index;
}

extern "C" void SweepProcs(void) {
    PROCNODE *pnode;
    for (pnode = B_002DD2B0; pnode != B_002DD2B8;) {
        if (pnode->links.gen != g_2dd598[0])
            pnode->links.gen = g_2dd598[0];
        PROCNODE *pnodeNext = ProcNodeFromLink(pnode->links.nextIndex, pnode->links.nextChunk);
        pnode = pnodeNext;
    }
    while (pnode != 0) {
        PROCNODE *pnodeDead = pnode;
        PROCNODE *pnodeNext = ProcNodeFromLink(pnodeDead->links.nextIndex, pnodeDead->links.nextChunk);
        pnode = pnodeNext;
        if (pnodeDead->links.gen != g_2dd598[0]) {
            UnlinkProcNode(pnodeDead);
            FreeSlotheapPv(&B_00452120, pnodeDead);
        }
    }
}
