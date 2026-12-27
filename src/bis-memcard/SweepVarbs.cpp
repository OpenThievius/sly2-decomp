// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
#include "sw.h"
typedef GCNODE<VARB_SIZE> VARBNODE;
extern "C" {
extern VARBNODE *B_002DD290;
extern VARBNODE *B_002DD298;
extern VARBNODE *B_004520C0[];
extern SLOTHEAP B_004520D0;
extern unsigned g_2dd598[];
void UnlinkVarbNode(VARBNODE *);
void FreeSlotheapPv(SLOTHEAP *, void *);
}

static inline VARBNODE *VarbNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_004520C0[pool] + index;
}

extern "C" void SweepVarbs(void) {
    VARBNODE *pnode;
    for (pnode = B_002DD290; pnode != B_002DD298;) {
        if (pnode->links.gen != g_2dd598[0])
            pnode->links.gen = g_2dd598[0];
        VARBNODE *pnodeNext = VarbNodeFromLink(pnode->links.nextIndex, pnode->links.nextChunk);
        pnode = pnodeNext;
    }
    while (pnode != 0) {
        VARBNODE *pnodeDead = pnode;
        VARBNODE *pnodeNext = VarbNodeFromLink(pnodeDead->links.nextIndex, pnodeDead->links.nextChunk);
        pnode = pnodeNext;
        if (pnodeDead->links.gen != g_2dd598[0]) {
            UnlinkVarbNode(pnodeDead);
            FreeSlotheapPv(&B_004520D0, pnodeDead);
        }
    }
}
