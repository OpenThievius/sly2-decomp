// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sidebag.h"
#include "sw.h"
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
extern VARB *B_002DD290;
extern VARB *B_002DD298;
extern VARB *B_004520C0[];
extern SLOTHEAP B_004520D0;
extern unsigned g_2dd598[];
void UnlinkVarbNode(VARB *);
}

static inline VARB *VarbNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_004520C0[pool] + index;
}

extern "C" void SweepVarbs(void) {
    VARB *pnode;
    for (pnode = B_002DD290; pnode != B_002DD298;) {
        if (pnode->node.gen != g_2dd598[0])
            pnode->node.gen = g_2dd598[0];
        VARB *pnodeNext = VarbNodeFromLink(pnode->node.nextIndex, pnode->node.nextChunk);
        pnode = pnodeNext;
    }
    while (pnode != 0) {
        VARB *pnodeDead = pnode;
        VARB *pnodeNext = VarbNodeFromLink(pnodeDead->node.nextIndex, pnodeDead->node.nextChunk);
        pnode = pnodeNext;
        if (pnodeDead->node.gen != g_2dd598[0]) {
            UnlinkVarbNode(pnodeDead);
            FreeSlotheapPv(&B_004520D0, pnodeDead);
        }
    }
}
