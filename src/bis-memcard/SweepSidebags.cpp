// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
#include "sw.h"
typedef GCNODE<SIDEBAG_SIZE> SIDEBAGNODE;
extern "C" {
extern SIDEBAGNODE *B_002DD2C0;
extern SIDEBAGNODE *B_002DD2C8;
extern SIDEBAGNODE *B_00452138[];
extern SLOTHEAP B_00452148;
extern unsigned g_2dd598[];
void UnlinkSidebagNode(SIDEBAGNODE *);
void FreeSlotheapPv(SLOTHEAP *, void *);
}

static inline SIDEBAGNODE *SidebagNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452138[pool] + index;
}

extern "C" void SweepSidebags(void) {
    SIDEBAGNODE *pnode;
    for (pnode = B_002DD2C0; pnode != B_002DD2C8;) {
        if (pnode->links.gen != g_2dd598[0])
            pnode->links.gen = g_2dd598[0];
        SIDEBAGNODE *pnodeNext = SidebagNodeFromLink(pnode->links.nextIndex, pnode->links.nextChunk);
        pnode = pnodeNext;
    }
    while (pnode != 0) {
        SIDEBAGNODE *pnodeDead = pnode;
        SIDEBAGNODE *pnodeNext = SidebagNodeFromLink(pnodeDead->links.nextIndex, pnodeDead->links.nextChunk);
        pnode = pnodeNext;
        if (pnodeDead->links.gen != g_2dd598[0]) {
            UnlinkSidebagNode(pnodeDead);
            FreeSlotheapPv(&B_00452148, pnodeDead);
        }
    }
}
