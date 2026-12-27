// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sidebag.h"
#include "sw.h"
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
extern SIDEBAG *B_002DD2C0;
extern SIDEBAG *B_002DD2C8;
extern SIDEBAG *B_00452138[];
extern SLOTHEAP B_00452148;
extern unsigned g_2dd598[];
void UnlinkSidebagNode(SIDEBAG *);
}

static inline SIDEBAG *SidebagNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452138[pool] + index;
}

extern "C" void SweepSidebags(void) {
    SIDEBAG *pnode;
    for (pnode = B_002DD2C0; pnode != B_002DD2C8;) {
        if (pnode->node.gen != g_2dd598[0])
            pnode->node.gen = g_2dd598[0];
        SIDEBAG *pnodeNext = SidebagNodeFromLink(pnode->node.nextIndex, pnode->node.nextChunk);
        pnode = pnodeNext;
    }
    while (pnode != 0) {
        SIDEBAG *pnodeDead = pnode;
        SIDEBAG *pnodeNext = SidebagNodeFromLink(pnodeDead->node.nextIndex, pnodeDead->node.nextChunk);
        pnode = pnodeNext;
        if (pnodeDead->node.gen != g_2dd598[0]) {
            UnlinkSidebagNode(pnodeDead);
            FreeSlotheapPv(&B_00452148, pnodeDead);
        }
    }
}
