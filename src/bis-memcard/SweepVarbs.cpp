// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "types.h"
#include "sidebag.h"
#include "sw.h"
extern "C" {
extern VARB *g_pvarbFirst;
extern VARB *g_pvarbMark;
extern VARB *g_apchunkVarb[];
extern unsigned g_2dd598[];
void UnlinkVarbNode(VARB *);
}

static inline VARB *VarbNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return g_apchunkVarb[pool] + index;
}

extern "C" void SweepVarbs(void) {
    VARB *pnode;
    for (pnode = g_pvarbFirst; pnode != g_pvarbMark;) {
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
            FreeSlotheapPv(&g_slotheapVarb, pnodeDead);
        }
    }
}
