// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
#include "sw.h"
typedef GCNODE<FRAME_SIZE> FRAMENODE;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
extern FRAMENODE *B_002DD2A0;
extern FRAMENODE *B_002DD2A8;
extern FRAMENODE *B_004520E8[];
extern SLOTHEAP B_004520F8;
extern unsigned g_2dd598[];
void UnlinkFrameNode(FRAMENODE *);
}

static inline FRAMENODE *FrameNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_004520E8[pool] + index;
}

extern "C" void SweepFrames(void) {
    FRAMENODE *pnode;
    for (pnode = B_002DD2A0; pnode != B_002DD2A8;) {
        if (pnode->links.gen != g_2dd598[0])
            pnode->links.gen = g_2dd598[0];
        FRAMENODE *pnodeNext = FrameNodeFromLink(pnode->links.nextIndex, pnode->links.nextChunk);
        pnode = pnodeNext;
    }
    while (pnode != 0) {
        FRAMENODE *pnodeDead = pnode;
        FRAMENODE *pnodeNext = FrameNodeFromLink(pnodeDead->links.nextIndex, pnodeDead->links.nextChunk);
        pnode = pnodeNext;
        if (pnodeDead->links.gen != g_2dd598[0]) {
            UnlinkFrameNode(pnodeDead);
            FreeSlotheapPv(&B_004520F8, pnodeDead);
        }
    }
}
