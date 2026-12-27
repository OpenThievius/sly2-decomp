// SPDX-License-Identifier: GPL-3.0-or-later
#include "timedcall.h"
#include "sw.h"
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
extern CPair *B_002DD280;
extern CPair *B_002DD288;
extern CPair *B_00452098[];
extern SLOTHEAP B_004520A8;
extern unsigned g_2dd598[];
void UnlinkPairNode(CPair *);
}

static inline CPair *PairNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452098[pool] + index;
}

extern "C" void SweepPairs(void) {
    CPair *pnode;
    for (pnode = B_002DD280; pnode != B_002DD288;) {
        if (pnode->links.gen != g_2dd598[0])
            pnode->links.gen = g_2dd598[0];
        CPair *pnodeNext = PairNodeFromLink(pnode->links.nextIndex, pnode->links.nextChunk);
        pnode = pnodeNext;
    }
    while (pnode != 0) {
        CPair *pnodeDead = pnode;
        CPair *pnodeNext = PairNodeFromLink(pnodeDead->links.nextIndex, pnodeDead->links.nextChunk);
        pnode = pnodeNext;
        if (pnodeDead->links.gen != g_2dd598[0]) {
            UnlinkPairNode(pnodeDead);
            FreeSlotheapPv(&B_004520A8, pnodeDead);
        }
    }
}
