/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "splicesizes.h"
#include "sly2.h"
#include "gcnode.h"
extern "C" {
extern unsigned g_cchunkFrame;
extern GCNODE<FRAME_SIZE> *g_apchunkFrame[];
}

/* the nodes are the slots of g_slotheapFrame (splicesizes.h); a chunk is 0x200 of them, as the heap's creation sets */
static inline void LocateGcNode(GCNODE<FRAME_SIZE> *pnode, unsigned *pinode, unsigned *pichunk)
{
    for (unsigned ichunk = 0; ichunk < g_cchunkFrame; ichunk++) {
        GCNODE<FRAME_SIZE> *pvChunk = g_apchunkFrame[ichunk];
        if (pvChunk <= pnode && pnode < (GCNODE<FRAME_SIZE> *)((char *)pvChunk + FRAME_SIZE * 0x200)) {
            *pinode = (unsigned)(pnode - pvChunk);
            *pichunk = ichunk;
            return;
        }
    }
    *pinode = 0;
    *pichunk = 0;
}


extern "C" void LinkFrameNode(void *pnode, GCNODE<FRAME_SIZE> **ppnodeHead)
{
    GCNODE<FRAME_SIZE> *pnodeAddress = (GCNODE<FRAME_SIZE> *)pnode;
    unsigned inode;
    unsigned ichunk;
    LocateGcNode(pnodeAddress, &inode, &ichunk);
    if (*ppnodeHead != 0) {
        GNODE *pold = (GNODE *)*ppnodeHead;
        pold->prevIndex = inode;
        pold->prevChunk = ichunk;
    }
    unsigned inodeOld;
    unsigned ichunkOld;
    LocateGcNode(*ppnodeHead, &inodeOld, &ichunkOld);
    GNODE *pnew = (GNODE *)pnode;
    pnew->nextIndex = inodeOld;
    pnew->nextChunk = ichunkOld;
    *ppnodeHead = pnodeAddress;
}
