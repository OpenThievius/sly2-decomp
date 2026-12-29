// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "timedcall.h"
#include "sw.h"
extern "C" {
extern CPair *g_ppairFirst;
extern CPair *g_ppairMark;
extern CPair *g_apchunkPair[];
extern unsigned g_2dd598[];
void UnlinkPairNode(CPair *);
}

static inline CPair *PairNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return g_apchunkPair[pool] + index;
}

extern "C" void SweepPairs(void) {
    CPair *pnode;
    for (pnode = g_ppairFirst; pnode != g_ppairMark;) {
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
            FreeSlotheapPv(&g_slotheapPair, pnodeDead);
        }
    }
}
