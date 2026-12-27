// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
#include "sw.h"
typedef GCNODE<PAIR_SIZE> PAIRNODE;
extern "C" {
extern PAIRNODE *B_002DD280;
extern PAIRNODE *B_002DD288;
extern PAIRNODE *B_00452098[];
extern SLOTHEAP B_004520A8;
extern unsigned g_2dd598[];
void UnlinkPairNode(PAIRNODE *);
void FreeSlotheapPv(SLOTHEAP *, void *);
}

static inline PAIRNODE *PairNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452098[pool] + index;
}

extern "C" void SweepPairs(void) {
    PAIRNODE *pnode;
    for (pnode = B_002DD280; pnode != B_002DD288;) {
        if (pnode->links.gen != g_2dd598[0])
            pnode->links.gen = g_2dd598[0];
        PAIRNODE *pnodeNext = PairNodeFromLink(pnode->links.nextIndex, pnode->links.nextChunk);
        pnode = pnodeNext;
    }
    while (pnode != 0) {
        PAIRNODE *pnodeDead = pnode;
        PAIRNODE *pnodeNext = PairNodeFromLink(pnodeDead->links.nextIndex, pnodeDead->links.nextChunk);
        pnode = pnodeNext;
        if (pnodeDead->links.gen != g_2dd598[0]) {
            UnlinkPairNode(pnodeDead);
            FreeSlotheapPv(&B_004520A8, pnodeDead);
        }
    }
}
