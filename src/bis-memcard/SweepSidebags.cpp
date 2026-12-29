// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "types.h"
#include "sidebag.h"
#include "sw.h"
extern "C" {
extern SIDEBAG *g_psidebagFirst;
extern SIDEBAG *g_psidebagMark;
extern SIDEBAG *g_apchunkSidebag[];
extern unsigned g_2dd598[];
void UnlinkSidebagNode(SIDEBAG *);
}

static inline SIDEBAG *SidebagNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return g_apchunkSidebag[pool] + index;
}

extern "C" void SweepSidebags(void) {
    SIDEBAG *pnode;
    for (pnode = g_psidebagFirst; pnode != g_psidebagMark;) {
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
            FreeSlotheapPv(&g_slotheapSidebag, pnodeDead);
        }
    }
}
